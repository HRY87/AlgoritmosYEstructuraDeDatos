#include "lista.h"

/* Deja la lista vacia */
void crearLista(t_lista* l)
{
    *l = NULL;
}

/* Inserta una copia del dato al comienzo de la lista (O(1)). Devuelve LISTA_LLENA si no hay memoria */
int insertarLista(t_lista* l, const void* dato, size_t tam)
{
    t_nodo* nue = (t_nodo*)malloc(sizeof(t_nodo));

    if(!nue)
        return LISTA_LLENA;

    nue->info = malloc(tam);

    if(!nue->info)
    {
        free(nue);
        return LISTA_LLENA;
    }

    memcpy(nue->info, dato, tam);
    nue->tamElem = tam;
    nue->sig = *l;
    *l = nue;

    return LISTA_OK;
}

/* Saca el primer elemento de la lista, copiandolo en dato y liberando su memoria */
int sacarLista(t_lista* l, void* dato, size_t tam)
{
    t_nodo* nae = *l;

    if(!nae)
        return LISTA_VACIA;

    memcpy(dato, nae->info, MINIMO(tam, nae->tamElem));
    *l = nae->sig;

    free(nae->info);
    free(nae);

    return LISTA_OK;
}

/* Libera todos los nodos y sus datos */
void vaciarLista(t_lista* l)
{
    t_nodo* nae;

    while(*l)
    {
        nae = *l;
        *l = nae->sig;
        free(nae->info);
        free(nae);
    }
}

/* Aplica la accion a cada elemento, de principio a fin */
void recorrerLista(t_lista* l, t_accion accion, void* param)
{
    while(*l)
    {
        accion((*l)->info, param);
        l = &(*l)->sig;
    }
}

/* Saca los nodos de a uno de la lista original y los inserta ordenados en una lista auxiliar.
   Usa >= para que el orden sea estable (los equivalentes mantienen su orden relativo) */
void ordenarListaInsercion(t_lista* l, t_cmp cmp)
{
    t_lista aux = NULL;
    t_lista* pos;
    t_nodo* nodo;

    while(*l)
    {
        nodo = *l;
        *l = nodo->sig;

        pos = &aux;
        while(*pos && cmp(nodo->info, (*pos)->info) >= 0)
            pos = &(*pos)->sig;

        nodo->sig = *pos;
        *pos = nodo;
    }

    *l = aux;
}

/* Invierte la lista: invierte el resto, y luego engancha el primer nodo al final del resto invertido */
void invertirListaRec(t_lista* l)
{
    t_lista resto;

    if(!*l || !(*l)->sig)
        return;

    resto = (*l)->sig;
    invertirListaRec(&resto);   /* resto queda apuntando al nuevo primer nodo */

    (*l)->sig->sig = *l;        /* el segundo nodo original ahora apunta al primero */
    (*l)->sig = NULL;           /* el primero pasa a ser el ultimo */
    *l = resto;
}
