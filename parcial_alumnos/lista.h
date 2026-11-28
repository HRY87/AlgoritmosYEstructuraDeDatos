#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#include <stdlib.h>
#include <string.h>

#define LISTA_OK            0
#define LISTA_VACIA         1
#define LISTA_LLENA         2
#define LISTA_DUPLICADO     3

#define MINIMO(X,Y)((X) < (Y) ? (X) : (Y))

typedef struct sNodo
{
    void* info;
    size_t tamElem;
    struct sNodo* sig;
}t_nodo;

typedef t_nodo* t_lista;

/* Funcion de comparacion: <0 si a va antes que b, 0 si son equivalentes, >0 si a va despues */
typedef int (*t_cmp)(const void*, const void*);
/* Accion a aplicar sobre cada elemento, con un parametro opcional */
typedef void (*t_accion)(const void*, void*);

void crearLista(t_lista* l);
int insertarLista(t_lista* l, const void* dato, size_t tam);
int sacarLista(t_lista* l, void* dato, size_t tam);
void vaciarLista(t_lista* l);

void recorrerLista(t_lista* l, t_accion accion, void* param);

/* Ordena por insercion reenlazando los nodos existentes (no los crea ni los borra) */
void ordenarListaInsercion(t_lista* l, t_cmp cmp);
/* Invierte la lista de forma recursiva reenlazando los nodos existentes */
void invertirListaRec(t_lista* l);

#endif // LISTA_H_INCLUDED
