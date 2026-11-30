#include <stdlib.h>
#include "disco.h"

/* Division redondeada hacia arriba, sin desbordar al sumar. */
static int techo(int n, int d) {
    return n / d + (n % d != 0);
}

/* First fit: busca el primer tramo libre suficientemente grande. */
static int buscarContiguos(const Disco *disco, int cantidad) {
    int consecutivos = 0;
    for (int i = 0; i < disco->totalBloques; i++) {
        consecutivos = disco->bloques[i] == 0 ? consecutivos + 1 : 0;
        if (consecutivos == cantidad)
            return i - cantidad + 1;
    }
    return -1;
}

int asignarArchivo(Disco *disco, Archivo *archivo) {
    if (!disco || !archivo || !disco->bloques || archivo->id <= 0 ||
        archivo->tamBytes <= 0 || disco->tamBloque <= 0 ||
        disco->totalBloques <= 0 || disco->metodo < CONTIGUA ||
        disco->metodo > INDEXADA || archivo->bloques || archivo->indices)
        return 0;

    int capacidad = disco->tamBloque;
    int indices = 0;
    if (disco->metodo == ENLAZADA) {
        capacidad -= TAM_PUNTERO;
        if (capacidad <= 0) return 0;
    }
    int datos = techo(archivo->tamBytes, capacidad);
    if (disco->metodo == INDEXADA) {
        int entradas = disco->tamBloque / TAM_PUNTERO;
        if (entradas == 0) return 0;
        indices = techo(datos, entradas);
    }
    if ((long long)datos + indices > disco->totalBloques) return 0;

    int inicio = -1;
    if (disco->metodo == CONTIGUA) {
        inicio = buscarContiguos(disco, datos);
        if (inicio < 0) return 0;
    } else {
        int libres = 0;
        for (int i = 0; i < disco->totalBloques; i++)
            if (disco->bloques[i] == 0) libres++;
        if (libres < datos + indices) return 0;
    }

    /* Reservar memoria antes de modificar el disco: fallo atomico. */
    int *lista = malloc((size_t)datos * sizeof *lista);
    int *listaIndices = indices ? malloc((size_t)indices * sizeof *listaIndices) : NULL;
    if (!lista || (indices && !listaIndices)) {
        free(lista);
        free(listaIndices);
        return 0;
    }

    if (disco->metodo == CONTIGUA) {
        for (int i = 0; i < datos; i++) {
            lista[i] = inicio + i;
            disco->bloques[lista[i]] = archivo->id;
        }
    } else {
        /* Primero los indices, luego los datos, usando bloques libres. */
        int j = 0, k = 0;
        for (int i = 0; i < disco->totalBloques && (j < indices || k < datos); i++) {
            if (disco->bloques[i] != 0) continue;
            disco->bloques[i] = archivo->id;
            if (j < indices) listaIndices[j++] = i;
            else lista[k++] = i;
        }
    }
    archivo->cantidadBloques = datos;
    archivo->bloques = lista;
    archivo->cantidadIndices = indices;
    archivo->indices = listaIndices;
    return 1;
}

void eliminarArchivo(Disco *disco, Archivo *archivo) {
    if (!disco || !archivo) return;
    for (int i = 0; i < archivo->cantidadBloques; i++)
        disco->bloques[archivo->bloques[i]] = 0;
    for (int i = 0; i < archivo->cantidadIndices; i++)
        disco->bloques[archivo->indices[i]] = 0;
    free(archivo->bloques);
    free(archivo->indices);
    archivo->bloques = NULL;
    archivo->indices = NULL;
    archivo->cantidadBloques = 0;
    archivo->cantidadIndices = 0;
}

int accederArchivo(Disco *disco, Archivo *archivo,
                   int posicionLogica, int *accesos) {
    if (!accesos) return -1;
    *accesos = 0;
    if (!disco || !archivo || !archivo->bloques || posicionLogica < 0 ||
        posicionLogica >= archivo->tamBytes || disco->tamBloque <= 0)
        return -1;
    int capacidad = disco->tamBloque;
    if (disco->metodo == ENLAZADA) capacidad -= TAM_PUNTERO;
    if (capacidad <= 0) return -1;
    int logico = posicionLogica / capacidad;
    if (logico >= archivo->cantidadBloques) return -1;

    switch (disco->metodo) {
        case CONTIGUA:
            *accesos = 1;
            return archivo->bloques[0] + logico;
        case ENLAZADA: {
            /* El vector representa la cadena de punteros en orden logico.
               Se simula la lectura de cada bloque hasta llegar al destino. */
            int fisico = -1;
            for (int i = 0; i <= logico; i++) {
                fisico = archivo->bloques[i];
                (*accesos)++;
            }
            return fisico;
        }
        case INDEXADA: {
            int entradas = disco->tamBloque / TAM_PUNTERO;
            if (!entradas || !archivo->indices ||
                logico / entradas >= archivo->cantidadIndices) return -1;
            /* Directorio de indices en memoria: una lectura del indice
               correspondiente y otra del bloque de datos. */
            int grupo = logico / entradas;
            int entrada = logico % entradas;
            *accesos = 2;
            return archivo->bloques[grupo * entradas + entrada];
        }
        default: return -1;
    }
}
