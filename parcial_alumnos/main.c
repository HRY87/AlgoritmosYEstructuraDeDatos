#include <stdio.h>
#include "lista.h"
#include "alumno.h"
#include "lote.h"

#define ARCH_LOTE   "alumnos.txt"

typedef struct
{
    const char* titulo;
    t_cmp comparar;
}t_criterio;

/* Muestra la lista completa con su encabezado */
static void mostrarLista(const char* titulo, t_lista* l)
{
    printf("\n=== %s ===\n", titulo);
    mostrarEncabezadoAlumno();
    recorrerLista(l, mostrarAlumno, NULL);
}

int main()
{
    static const t_criterio criterios[] =
    {
        {"Ordenado por DNI",                                  compararPorDni},
        {"Ordenado por Apellido, Nombres y DNI",              compararPorApellidoNombresDni},
        {"Ordenado por Carrera, Apellido, Nombres y DNI",     compararPorCarreraApellidoNombresDni},
        {"Ordenado por Mejor Promedio",                       compararPorMejorPromedio},
        {"Ordenado por Carrera y Mejor Promedio sin aplazos", compararPorCarreraMejorPromedioSinAplazos}
    };
    const size_t cantCriterios = sizeof(criterios) / sizeof(*criterios);
    size_t i;
    t_lista lista;
    int ret;

    crearLista(&lista);

    ret = cargarLote(ARCH_LOTE, &lista);

    if(ret != LOTE_OK)
    {
        printf("Error al cargar el lote \"%s\" (codigo %d)\n", ARCH_LOTE, ret);
        vaciarLista(&lista);
        return ret;
    }

    mostrarLista("Lista original (orden de carga)", &lista);

    for(i = 0; i < cantCriterios; i++)
    {
        ordenarListaInsercion(&lista, criterios[i].comparar);
        mostrarLista(criterios[i].titulo, &lista);
    }

    ordenarListaInsercion(&lista, compararPorDni);
    invertirListaRec(&lista);
    mostrarLista("Lista por DNI invertida", &lista);

    vaciarLista(&lista);

    return 0;
}
