#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <io.h>
#include <fcntl.h>
#include <time.h>
#include <limits.h>
#include <omp.h>

#define N_ITER 10 // number of simulation iterations
#define DT 0.01f // time step
#define SOFTENING 1e-9f // to avoid zero divisors

/*
 * Each body holds coordinate positions (i.e., x, y, and z) and
 * velocities (i.e., vx, vy, and vz).
 */
typedef struct { float x, y, z, vx, vy, vz; } Body;

/*
 * Compute the gravitational impact among all pairs of bodies in 
 * the system.
 */
void body_force(Body *p, float dt, int n) {
  for (int i = 0; i < n; ++i) {
    float fx = 0.0f; 
    float fy = 0.0f; 
    float fz = 0.0f;

    for (int j = 0; j < n; j++) {
      if (i == j) continue;
      float dx = p[j].x - p[i].x;
      float dy = p[j].y - p[i].y;
      float dz = p[j].z - p[i].z;
      float sqrd_dist = dx*dx + dy*dy + dz*dz + SOFTENING;
      float inv_dist = 1.0f / sqrtf(sqrd_dist);
      float inv_dist3 = inv_dist * inv_dist * inv_dist;

      fx += dx * inv_dist3; 
      fy += dy * inv_dist3; 
      fz += dz * inv_dist3;
    }

    p[i].vx += dt*fx; 
    p[i].vy += dt*fy; 
    p[i].vz += dt*fz;
  }
}

/*
 * Read a binary dataset with initilized bodies.
 */
Body* read_dataset(int *nbodies) {
  // Força modo binário para stdin
  if (_setmode(_fileno(stdin), _O_BINARY) == -1) {
    fprintf(stderr, "Erro ao configurar modo binário para stdin\n");
    exit(EXIT_FAILURE);
  }

  // Configura o buffer de entrada
  if (setvbuf(stdin, NULL, _IONBF, 0) != 0) {
    fprintf(stderr, "Erro ao configurar buffer de entrada\n");
    exit(EXIT_FAILURE);
  }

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

  if (file_size <= 0 || file_size % sizeof(Body) != 0 ||
      (unsigned long)file_size / sizeof(Body) > INT_MAX) {
    fprintf(stderr, "Invalid dataset size\n");
    exit(EXIT_FAILURE);
  }
  // Calculamos o número de corpos baseado no tamanho do arquivo
  *nbodies = file_size / sizeof(Body);
  fprintf(stderr, "Tamanho do arquivo: %ld bytes\n", file_size);
  fprintf(stderr, "Tamanho de cada corpo: %zu bytes\n", sizeof(Body));
  fprintf(stderr, "Número de corpos: %d\n", *nbodies);

  // Alocamos memória para os corpos
  Body *bodies = (Body *)malloc(*nbodies * sizeof(Body));
  if (!bodies) {
    fprintf(stderr, "Erro ao alocar memória\n");
    exit(EXIT_FAILURE);
  }

  // Lemos todos os corpos de uma vez
  size_t bytes_read = fread(bodies, 1, file_size, stdin);
  fprintf(stderr, "Bytes lidos: %zu\n", bytes_read);

  if (bytes_read != file_size) {
    fprintf(stderr, "Erro ao ler corpos. Bytes esperados: %ld, Bytes lidos: %zu\n", 
            file_size, bytes_read);
    exit(EXIT_FAILURE);
  }

  fprintf(stderr, "Corpos lidos com sucesso\n");
  return bodies;
}

/*
 * Write simulation results into a binary dataset.
 */
void write_dataset(const int nbodies, Body *bodies) {
  // Força modo binário para stdout
  if (_setmode(_fileno(stdout), _O_BINARY) == -1) {
    fprintf(stderr, "Erro ao configurar modo binário para stdout\n");
    exit(EXIT_FAILURE);
  }

  int b = fwrite(bodies, nbodies * sizeof(Body), 1, stdout);
  if (b != 1) {
    fprintf(stderr,"\nError writing to output\n");
    exit(EXIT_FAILURE);
  }
}

int main(int argc,char **argv) {
  int nbodies;
  double start_time, end_time;

  Body *bodies = read_dataset(&nbodies);

  // Medição de tempo
  start_time = omp_get_wtime();

  /*
   * At each simulation iteration, interbody forces are computed,
   * and bodies' positions are integrated.
   */
  for (int iter = 0; iter < N_ITER; iter++) {
    body_force(bodies, DT, nbodies);

    for (int i = 0; i < nbodies; i++) {
      bodies[i].x += bodies[i].vx * DT;
      bodies[i].y += bodies[i].vy * DT;
      bodies[i].z += bodies[i].vz * DT;
    }
  }

  end_time = omp_get_wtime();
  fprintf(stderr, "Tempo de execução: %.6f segundos\n", end_time - start_time);

  write_dataset(nbodies, bodies);

  free(bodies);
  
  exit(EXIT_SUCCESS);
}
