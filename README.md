# Tarea 3 - Sistemas Operativos

## Integrantes

- Rodrigo Ruz
- José Peña

## Descripción

El programa simula la asignación de archivos en un disco utilizando los métodos de asignación contigua, enlazada e indexada. Los archivos y bloques se representan en memoria, por lo que no se crean archivos físicos en el disco.

## Compilación y ejecución

El programa fue desarrollado en C para Linux.

Para compilar se debe ejecutar:

```bash
make
```

Luego, para iniciar la simulación:

```bash
./simulador
```

También se puede ejecutar en modo rápido, sin esperar los segundos reales de la simulación:

```bash
./simulador --rapido
```

## Funcionamiento

Al iniciar el programa se solicitan los siguientes datos:

- Tamaño del disco en MB.
- Tamaño de los bloques en KB.
- Método de asignación.
- Tamaño mínimo y máximo de los archivos en KB.

Cada dos segundos se genera un archivo de tamaño aleatorio dentro del rango ingresado. Desde los 30 segundos, cada cinco segundos se elimina un archivo aleatorio y se realiza un acceso a una posición lógica de otro archivo.

El programa muestra los bloques asignados, la posición lógica consultada, el bloque físico correspondiente y la cantidad de accesos necesarios.

## Métodos de asignación

- **Contigua:** busca el primer conjunto de bloques libres consecutivos que permita almacenar el archivo.
- **Enlazada:** utiliza bloques libres sin necesidad de que sean consecutivos. Se consideran 4 bytes por puntero en cada bloque.
- **Indexada:** utiliza bloques índice que contienen las referencias a los bloques de datos. Cada referencia ocupa 4 bytes y se pueden utilizar varios bloques índice si es necesario. Se considera que el directorio de índices está en memoria.

## Estadísticas

La simulación termina cuando no es posible almacenar un nuevo archivo. Al finalizar se muestra:

- Cantidad de archivos creados, eliminados y activos.
- Porcentaje de utilización del disco.
- Fragmentación externa.
- Promedio de accesos realizados.
- Tiempo de simulación.

La fragmentación externa se calcula como el porcentaje de bloques libres que no pertenecen al mayor tramo libre consecutivo. Si no hay bloques libres, se muestra un 0%.

## Pruebas

Para ejecutar las pruebas unitarias y de integración:

```bash
make test
```

Para eliminar los archivos generados durante la compilación:

```bash
make clean
```

## Organización del código

- `main.c`: configuración, simulación, tiempos y estadísticas.
- `disco.c`: asignación, eliminación y acceso a los archivos.
- `disco.h`: estructuras y funciones compartidas.
- `Makefile`: compilación y ejecución de pruebas.
- `tests/`: pruebas del programa.
