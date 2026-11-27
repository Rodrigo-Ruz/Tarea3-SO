
#ifndef DISCO_H
#define DISCO_H

#define CONTIGUA 1
#define ENLAZADA 2
#define INDEXADA 3
#define TAM_PUNTERO 4

typedef struct {
    int id;
    int tamBytes;
    int cantidadBloques;
    int *bloques;
    int cantidadIndices;
    int *indices;
} Archivo;

typedef struct {
    int totalBloques;
    int tamBloque;
    int *bloques;
    int metodo;
} Disco;

int asignarArchivo(Disco *disco, Archivo *archivo);

void eliminarArchivo(Disco *disco, Archivo *archivo);

int accederArchivo(Disco *disco, Archivo *archivo,
                   int posicionLogica, int *accesos);

#endif
