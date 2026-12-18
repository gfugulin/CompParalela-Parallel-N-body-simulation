#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <omp.h> // Adicionando OpenMP
#include <time.h> // Para medição de tempo
#include <io.h>
#include <fcntl.h>
#include <limits.h>
#include <errno.h>

#define N_ITER 10 // number of simulation iterations
#define DT 0.01f // time step
#define SOFTENING 1e-9f // to avoid zero divisors
#define BLOCK_SIZE 32 // Tamanho do bloco para tiling

/*
 * Each body holds coordinate positions (i.e., x, y, and z) and
 * velocities (i.e., vx, vy, and vz).
 */
typedef struct { float x, y, z, vx, vy, vz; } Body;

// Estrutura otimizada para melhor localidade de cache
typedef struct {
    float *x, *y, *z;    // Posições
    float *vx, *vy, *vz; // Velocidades
} BodyArray;

// Aloca arrays alinhados
BodyArray* allocate_bodies(int n) {
    BodyArray *bodies = (BodyArray*)malloc(sizeof(BodyArray));
    if (!bodies) {
        fprintf(stderr, "Error allocating bodies\n");
        exit(EXIT_FAILURE);
    }
    
    // Aloca arrays usando malloc
    bodies->x = (float*)malloc(n * sizeof(float));
    bodies->y = (float*)malloc(n * sizeof(float));
    bodies->z = (float*)malloc(n * sizeof(float));
    bodies->vx = (float*)malloc(n * sizeof(float));
    bodies->vy = (float*)malloc(n * sizeof(float));
    bodies->vz = (float*)malloc(n * sizeof(float));
    if (!bodies->x || !bodies->y || !bodies->z || !bodies->vx || !bodies->vy || !bodies->vz) {
        fprintf(stderr, "Error allocating body arrays\n");
        exit(EXIT_FAILURE);
    }
    
    return bodies;
}

// Libera arrays alinhados
void free_bodies(BodyArray *bodies) {
    free(bodies->x);
    free(bodies->y);
    free(bodies->z);
    free(bodies->vx);
    free(bodies->vy);
    free(bodies->vz);
    free(bodies);
}

/*
 * Compute the gravitational impact among all pairs of bodies in 
 * the system.
 */
void body_force(BodyArray *p, float dt, int n) {
    // Arrays para armazenar as forças
    float *fx = (float*)calloc(n, sizeof(float));
    float *fy = (float*)calloc(n, sizeof(float));
    float *fz = (float*)calloc(n, sizeof(float));
    if (!fx || !fy || !fz) {
        fprintf(stderr, "Error allocating force arrays\n");
        exit(EXIT_FAILURE);
    }
    
    #pragma omp parallel
    {
        // Arrays privados para cada thread
        float *fx_local = (float*)calloc(n, sizeof(float));
        float *fy_local = (float*)calloc(n, sizeof(float));
        float *fz_local = (float*)calloc(n, sizeof(float));
        if (!fx_local || !fy_local || !fz_local) {
            fprintf(stderr, "Error allocating thread force arrays\n");
            exit(EXIT_FAILURE);
        }
        
        // Paraleliza apenas o laço externo para garantir ordem
        #pragma omp for schedule(dynamic, BLOCK_SIZE)
        for (int i = 0; i < n; i++) {
            // Para cada corpo i, calcula a força com todos os outros corpos j
            for (int j = 0; j < n; j++) {
                if (i != j) { // Evita auto-interação
                    float dx = p->x[j] - p->x[i];
                    float dy = p->y[j] - p->y[i];
                    float dz = p->z[j] - p->z[i];
                    
                    float sqrd_dist = dx*dx + dy*dy + dz*dz + SOFTENING;
                    float inv_dist = 1.0f / sqrtf(sqrd_dist);
                    float inv_dist3 = inv_dist * inv_dist * inv_dist;
                    
                    float force = inv_dist3;
                    
                    // Aplica a força apenas no corpo i (não aplica simetria aqui)
                    fx_local[i] += dx * force;
                    fy_local[i] += dy * force;
                    fz_local[i] += dz * force;
                }
            }
        }
        
        // Reduz as forças locais para o array global
        #pragma omp critical
        {
            for (int i = 0; i < n; i++) {
                fx[i] += fx_local[i];
                fy[i] += fy_local[i];
                fz[i] += fz_local[i];
            }
        }
        
        free(fx_local);
        free(fy_local);
        free(fz_local);
    }
    
    // Atualiza velocidades
    #pragma omp parallel for simd
    for (int i = 0; i < n; i++) {
        p->vx[i] += dt * fx[i];
        p->vy[i] += dt * fy[i];
        p->vz[i] += dt * fz[i];
    }
    
    free(fx);
    free(fy);
    free(fz);
}

// Atualiza posições de forma otimizada
void update_positions(BodyArray *p, float dt, int n) {
    #pragma omp parallel for simd
    for (int i = 0; i < n; i++) {
        p->x[i] += p->vx[i] * dt;
        p->y[i] += p->vy[i] * dt;
        p->z[i] += p->vz[i] * dt;
    }
}

/*
 * Read a binary dataset with initilized bodies.
 */
BodyArray* read_dataset(int *nbodies) {
    // Obtemos o tamanho do arquivo
    if (fseek(stdin, 0, SEEK_END) != 0) {
        fprintf(stderr, "Erro ao buscar fim do arquivo\n");
        exit(EXIT_FAILURE);
    }

    long file_size = ftell(stdin);
    if (file_size < 0) {
        fprintf(stderr, "Erro ao obter tamanho do arquivo\n");
        exit(EXIT_FAILURE);
    }

    if (fseek(stdin, 0, SEEK_SET) != 0) {
        fprintf(stderr, "Erro ao voltar ao início do arquivo\n");
        exit(EXIT_FAILURE);
    }

    if (file_size <= 0 || file_size % (6 * sizeof(float)) != 0 ||
        (unsigned long)file_size / (6 * sizeof(float)) > INT_MAX / 6) {
        fprintf(stderr, "Invalid dataset size\n");
        exit(EXIT_FAILURE);
    }
    // Calculamos o número de corpos baseado no tamanho do arquivo
    *nbodies = file_size / (6 * sizeof(float));
    fprintf(stderr, "Tamanho do arquivo: %ld bytes\n", file_size);
    fprintf(stderr, "Tamanho de cada corpo: %zu bytes\n", 6 * sizeof(float));
    fprintf(stderr, "Número de corpos: %d\n", *nbodies);

    // Alocamos memória para os corpos
    BodyArray *bodies = allocate_bodies(*nbodies);
    if (!bodies) {
        fprintf(stderr, "Erro ao alocar memória\n");
        exit(EXIT_FAILURE);
    }

    // Lemos todos os corpos de uma vez
    float *temp = (float*)malloc(file_size);
    if (!temp) {
        fprintf(stderr, "Erro ao alocar memória temporária\n");
        exit(EXIT_FAILURE);
    }

    size_t bytes_read = fread(temp, 1, file_size, stdin);
    fprintf(stderr, "Bytes lidos: %zu\n", bytes_read);

    if (bytes_read != file_size) {
        fprintf(stderr, "Erro ao ler corpos. Bytes esperados: %ld, Bytes lidos: %zu\n", 
                file_size, bytes_read);
        exit(EXIT_FAILURE);
    }

    // Converte para o formato otimizado
    for (int i = 0; i < *nbodies; i++) {
        bodies->x[i] = temp[i*6 + 0];
        bodies->y[i] = temp[i*6 + 1];
        bodies->z[i] = temp[i*6 + 2];
        bodies->vx[i] = temp[i*6 + 3];
        bodies->vy[i] = temp[i*6 + 4];
        bodies->vz[i] = temp[i*6 + 5];
    }

    free(temp);
    fprintf(stderr, "Corpos lidos com sucesso\n");
    return bodies;
}

/*
 * Write simulation results into a binary dataset.
 */
void write_dataset(const int nbodies, BodyArray *bodies) {
    // Converte para o formato antigo
    float *temp = (float*)malloc((size_t)nbodies * 6 * sizeof(float));
    if (!temp) {
        fprintf(stderr, "Error allocating output buffer\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < nbodies; i++) {
        temp[i*6 + 0] = bodies->x[i];
        temp[i*6 + 1] = bodies->y[i];
        temp[i*6 + 2] = bodies->z[i];
        temp[i*6 + 3] = bodies->vx[i];
        temp[i*6 + 4] = bodies->vy[i];
        temp[i*6 + 5] = bodies->vz[i];
    }
    
    int b = fwrite(temp, nbodies * 6 * sizeof(float), 1, stdout);
    if (b != 1) {
        fprintf(stderr, "\nError writing to output\n");
        exit(EXIT_FAILURE);
    }
    
    free(temp);
}

int main(int argc, char **argv) {
    // Força modo binário para stdin e stdout (Windows)
    if (_setmode(_fileno(stdin), _O_BINARY) == -1) {
        fprintf(stderr, "Erro ao configurar modo binário para stdin\n");
        exit(EXIT_FAILURE);
    }
    if (_setmode(_fileno(stdout), _O_BINARY) == -1) {
        fprintf(stderr, "Erro ao configurar modo binário para stdout\n");
        exit(EXIT_FAILURE);
    }

    int nbodies;
    double start_time, end_time;
    
    // Configuração do número de threads
    int num_threads = 4;
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [threads]\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (argc > 1) {
        char *end;
        errno = 0;
        long parsed = strtol(argv[1], &end, 10);
        if (errno || end == argv[1] || *end || parsed < 1 || parsed > INT_MAX) {
            fprintf(stderr, "Invalid thread count\n");
            return EXIT_FAILURE;
        }
        num_threads = (int)parsed;
    }
    omp_set_num_threads(num_threads);
    
    BodyArray *bodies = read_dataset(&nbodies);
    
    // Medição de tempo mais precisa
    start_time = omp_get_wtime();
    
    for (int iter = 0; iter < N_ITER; iter++) {
        body_force(bodies, DT, nbodies);
        update_positions(bodies, DT, nbodies);
    }
    
    end_time = omp_get_wtime();
    fprintf(stderr, "Tempo de execução: %.6f segundos\n", end_time - start_time);
    
    write_dataset(nbodies, bodies);
    free_bodies(bodies);
    
    exit(EXIT_SUCCESS);
}
