
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include "disco.h"

int contarLibres(Disco *disco) {
    int libres = 0;

    for (int i = 0; i < disco->totalBloques; i++) {
        if (disco->bloques[i] == 0)
            libres++;
    }

    return libres;
}

double fragmentacion(Disco *disco) {
    int libres = 0;
    int consecutivos = 0;
    int mayor = 0;

    for (int i = 0; i < disco->totalBloques; i++) {
        if (disco->bloques[i] == 0) {
            libres++;
            consecutivos++;

            if (consecutivos > mayor)
                mayor = consecutivos;
        } else {
            consecutivos = 0;
        }
    }

    if (libres == 0)
        return 0;

    return 100.0 * (libres - mayor) / libres;
}

int main(int argc, char **argv) {
    int rapido = argc == 2 && strcmp(argv[1], "--rapido") == 0;
    if (argc > 1 && !rapido) {
        fprintf(stderr, "Uso: %s [--rapido]\n", argv[0]);
        return 1;
    }
    setvbuf(stdout, NULL, _IONBF, 0);
    Disco disco;
    int tamDiscoMB, tamBloqueKB;
    int minArchivo, maxArchivo;

    srand(time(NULL));

    printf("=== Simulador de disco ===\n");

    printf("Tamano del disco (MB): ");
    if (scanf("%d", &tamDiscoMB) != 1)
        return 1;

    printf("Tamano del bloque (KB): ");
    if (scanf("%d", &tamBloqueKB) != 1)
        return 1;

    printf("\n1. Contigua\n");
    printf("2. Enlazada\n");
    printf("3. Indexada\n");
    printf("Metodo: ");
    if (scanf("%d", &disco.metodo) != 1)
        return 1;

    printf("Tamano minimo de archivo (KB): ");
    if (scanf("%d", &minArchivo) != 1)
        return 1;

    printf("Tamano maximo de archivo (KB): ");
    if (scanf("%d", &maxArchivo) != 1)
        return 1;

    if (tamDiscoMB <= 0 || tamDiscoMB > 2047 ||
        tamBloqueKB <= 0 || tamBloqueKB > 2097151 ||
        minArchivo <= 0 || maxArchivo < minArchivo ||
        maxArchivo > 2097151 ||
        disco.metodo < 1 || disco.metodo > 3) {
        printf("Parametros incorrectos.\n");
        return 1;
    }

    disco.tamBloque = tamBloqueKB * 1024;
    disco.totalBloques =
        (tamDiscoMB * 1024) / tamBloqueKB;

    if (disco.totalBloques == 0) {
        printf("El disco no tiene bloques suficientes.\n");
        return 1;
    }

    disco.bloques = calloc(disco.totalBloques,
                          sizeof(int));

    Archivo *archivos = calloc(disco.totalBloques,
                               sizeof(Archivo));

    if (disco.bloques == NULL || archivos == NULL) {
        printf("Error de memoria.\n");
        free(disco.bloques);
        free(archivos);
        return 1;
    }

    if (rapido) printf("Modo rapido: segundos simulados sin espera real.\n");
    printf("\nTotal de bloques: %d\n",
           disco.totalBloques);

    int activos = 0;
    int creados = 0;
    int eliminados = 0;
    int tiempo = 0;
    int consultas = 0;
    long long totalAccesos = 0;

    while (1) {
        if (!rapido) sleep(1);
        tiempo++;

        // Creacion cada 2 segundos
        if (tiempo % 2 == 0) {
            Archivo nuevo = {0};

            nuevo.id = creados + 1;
            nuevo.tamBytes = (minArchivo +
                rand() % (maxArchivo - minArchivo + 1))
                * 1024;

            if (!asignarArchivo(&disco, &nuevo)) {
                printf("\nNo se pudo guardar el archivo %d.\n",
                       nuevo.id);
                printf("Bloques libres al fallar: %d\n", contarLibres(&disco));
                break;
            }

            archivos[activos++] = nuevo;
            creados++;

            printf("[%ds] Archivo %d creado (%d KB)\n",
                   tiempo, nuevo.id,
                   nuevo.tamBytes / 1024);
            printf("Bloques de datos (%d):", nuevo.cantidadBloques);
            for (int i = 0; i < nuevo.cantidadBloques; i++)
                printf(" %d", nuevo.bloques[i]);
            printf("\n");
            if (nuevo.cantidadIndices > 0) {
                printf("Bloques indice (%d):", nuevo.cantidadIndices);
                for (int i = 0; i < nuevo.cantidadIndices; i++)
                    printf(" %d", nuevo.indices[i]);
                printf("\n");
            }
        }

        // Eliminacion y acceso desde los 30 segundos
        if (tiempo >= 30 && tiempo % 5 == 0) {

            if (activos > 0) {
                int elegido = rand() % activos;

                printf("[%ds] Archivo %d eliminado\n",
                       tiempo, archivos[elegido].id);

                eliminarArchivo(&disco, &archivos[elegido]);

                archivos[elegido] = archivos[activos - 1];
                activos--;
                eliminados++;
            }

            if (activos > 0) {
                int elegido = rand() % activos;
                int posicion = rand() %
                               archivos[elegido].tamBytes;
                int accesos = 0;

                int fisico = accederArchivo(
                    &disco, &archivos[elegido],
                    posicion, &accesos);

                printf("[%ds] Acceso al archivo %d\n",
                       tiempo, archivos[elegido].id);

                printf("Posicion logica: %d bytes\n",
                       posicion);
                printf("Bloque fisico: %d\n", fisico);
                printf("Accesos necesarios: %d\n", accesos);

                if (fisico >= 0) {
                    totalAccesos += accesos;
                    consultas++;
                }
            }
        }

        if (tiempo % 2 == 0 ||
            (tiempo >= 30 && tiempo % 5 == 0)) {

            printf("Bloques libres: %d\n",
                   contarLibres(&disco));

            printf("Fragmentacion externa: %.2f%%\n\n",
                   fragmentacion(&disco));
        }
    }

    printf("\n=== Estadisticas finales ===\n");
    printf("Tiempo: %d segundos\n", tiempo);
    printf("Archivos creados: %d\n", creados);
    printf("Archivos eliminados: %d\n", eliminados);
    printf("Archivos activos: %d\n", activos);

    printf("Utilizacion del disco: %.2f%%\n",
           100.0 * (disco.totalBloques -
           contarLibres(&disco)) / disco.totalBloques);

    printf("Fragmentacion externa: %.2f%%\n",
           fragmentacion(&disco));

    if (consultas > 0) {
        printf("Promedio de accesos: %.2f\n",
               (double)totalAccesos / consultas);
    } else {
        printf("No se realizaron accesos.\n");
    }

    for (int i = 0; i < activos; i++) {
        eliminarArchivo(&disco, &archivos[i]);
    }

    free(archivos);
    free(disco.bloques);

    return 0;
}
