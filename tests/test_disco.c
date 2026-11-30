#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "disco.h"

static void probar(int metodo) {
    int mapa[12] = {0};
    Disco d = {12, 16, mapa, metodo};
    Archivo a = {.id=1, .tamBytes=49};
    assert(asignarArchivo(&d, &a));
    int capacidad = metodo == ENLAZADA ? 12 : 16;
    int datos = metodo == ENLAZADA ? 5 : 4;
    assert(a.cantidadBloques == datos);
    assert(a.cantidadIndices == (metodo == INDEXADA ? 1 : 0));
    for (int p=0; p<a.tamBytes; p++) {
        int accesos;
        assert(accederArchivo(&d,&a,p,&accesos)==a.bloques[p/capacidad]);
        assert(accesos==(metodo==CONTIGUA?1:metodo==ENLAZADA?p/capacidad+1:2));
    }
    int accesos;
    assert(accederArchivo(&d,&a,-1,&accesos)==-1 && accesos==0);
    assert(accederArchivo(&d,&a,49,&accesos)==-1);
    int copia[12]; memcpy(copia,mapa,sizeof mapa);
    Archivo b={.id=2,.tamBytes=1000};
    assert(!asignarArchivo(&d,&b));
    assert(memcmp(copia,mapa,sizeof mapa)==0);
    eliminarArchivo(&d,&a);
    for(int i=0;i<12;i++) assert(mapa[i]==0);
    assert(!a.bloques && !a.indices);
}

int main(void) {
    for(int m=1;m<=3;m++) probar(m);
    /* Cuatro huecos aislados: contigua falla, enlazada e indexada caben. */
    int mapa[8]={0,9,0,9,0,9,0,9};
    Disco d={8,16,mapa,CONTIGUA};
    Archivo a={.id=1,.tamBytes=32};
    assert(!asignarArchivo(&d,&a));
    d.metodo=ENLAZADA;
    assert(asignarArchivo(&d,&a));
    assert(a.cantidadBloques==3 && a.bloques[2]==4);
    eliminarArchivo(&d,&a);
    d.metodo=INDEXADA;
    assert(asignarArchivo(&d,&a));
    assert(a.indices[0]==0 && a.bloques[0]==2 && a.bloques[1]==4);
    eliminarArchivo(&d,&a);
    for(int i=0;i<8;i++) assert(mapa[i]==(i%2?9:0));
    /* Cinco bloques de datos necesitan dos indices de cuatro entradas. */
    int mapa2[7]={0};
    Disco d2={7,16,mapa2,INDEXADA};
    Archivo b={.id=2,.tamBytes=65};
    assert(asignarArchivo(&d2,&b));
    assert(b.cantidadIndices==2 && b.cantidadBloques==5);
    int accesos;
    assert(accederArchivo(&d2,&b,64,&accesos)==b.bloques[4] && accesos==2);
    eliminarArchivo(&d2,&b);
    for(int i=0;i<7;i++) assert(mapa2[i]==0);
    puts("Pruebas unitarias OK");
    return 0;
}
