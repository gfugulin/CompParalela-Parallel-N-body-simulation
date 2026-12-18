#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EPSILON 1e-6

typedef struct { float x, y, z, vx, vy, vz; } Body;

int compare_files(const char *file1, const char *file2) {
    FILE *f1 = fopen(file1, "rb");
    FILE *f2 = fopen(file2, "rb");
    
    if (!f1 || !f2) {
        printf("Erro ao abrir arquivos\n");
        if (f1) fclose(f1);
        if (f2) fclose(f2);
        return 1;
    }

    // Obtém tamanho dos arquivos
    fseek(f1, 0, SEEK_END);
    fseek(f2, 0, SEEK_END);
    long size1 = ftell(f1);
    long size2 = ftell(f2);
    
    if (size1 <= 0 || size2 <= 0 || size1 != size2 || size1 % sizeof(Body) != 0) {
        printf("Arquivos têm tamanhos diferentes: %ld vs %ld\n", size1, size2);
        fclose(f1);
        fclose(f2);
        return 1;
    }

    // Volta ao início
    rewind(f1);
    rewind(f2);

    // Calcula número de corpos
    int nbodies = size1 / sizeof(Body);
    printf("Número de corpos: %d\n", nbodies);

    // Lê e compara os corpos
    Body *b1 = malloc(size1);
    Body *b2 = malloc(size2);
    
    if (!b1 || !b2) {
        printf("Erro ao alocar memória\n");
        free(b1);
        free(b2);
        fclose(f1);
        fclose(f2);
        return 1;
    }

    if (fread(b1, 1, size1, f1) != (size_t)size1 ||
        fread(b2, 1, size2, f2) != (size_t)size2) {
        fprintf(stderr, "Error reading files\n");
        free(b1); free(b2); fclose(f1); fclose(f2);
        return 1;
    }

    int different = 0;
    for (int i = 0; i < nbodies; i++) {
        if (!isfinite(b1[i].x) || !isfinite(b1[i].y) || !isfinite(b1[i].z) ||
            !isfinite(b1[i].vx) || !isfinite(b1[i].vy) || !isfinite(b1[i].vz) ||
            !isfinite(b2[i].x) || !isfinite(b2[i].y) || !isfinite(b2[i].z) ||
            !isfinite(b2[i].vx) || !isfinite(b2[i].vy) || !isfinite(b2[i].vz) ||
            fabs(b1[i].x - b2[i].x) > EPSILON ||
            fabs(b1[i].y - b2[i].y) > EPSILON ||
            fabs(b1[i].z - b2[i].z) > EPSILON ||
            fabs(b1[i].vx - b2[i].vx) > EPSILON ||
            fabs(b1[i].vy - b2[i].vy) > EPSILON ||
            fabs(b1[i].vz - b2[i].vz) > EPSILON) {
            printf("Diferença encontrada no corpo %d:\n", i);
            printf("  Arquivo 1: x=%.6f y=%.6f z=%.6f vx=%.6f vy=%.6f vz=%.6f\n",
                   b1[i].x, b1[i].y, b1[i].z, b1[i].vx, b1[i].vy, b1[i].vz);
            printf("  Arquivo 2: x=%.6f y=%.6f z=%.6f vx=%.6f vy=%.6f vz=%.6f\n",
                   b2[i].x, b2[i].y, b2[i].z, b2[i].vx, b2[i].vy, b2[i].vz);
            different = 1;
            break;
        }
    }

    if (!different) {
        printf("Arquivos são idênticos (dentro da precisão de %e)\n", EPSILON);
    }

    free(b1);
    free(b2);
    fclose(f1);
    fclose(f2);
    return different;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Uso: %s arquivo1 arquivo2\n", argv[0]);
        return 1;
    }

    return compare_files(argv[1], argv[2]);
}
