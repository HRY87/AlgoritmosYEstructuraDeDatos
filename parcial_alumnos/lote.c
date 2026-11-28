#include <stdio.h>
#include "lote.h"
#include "alumno.h"

#define TAM_LINEA   1024    /* 50 materias * 15 caracteres + datos del alumno */

/* Lee las materias de un texto "cod:cursada:nota,cod:cursada:nota".
   Termina al llegar a CANT_MATERIAS o cuando no se puede leer una materia mas */
static void parsearMaterias(const char* texto, t_materias* mats)
{
    t_materia* mat = mats->materias;
    int leidos;

    mats->cantMaterias = 0;

    /* %6[^:] se corresponde con TAM_COD_CURSADA - 1 */
    while(mats->cantMaterias < CANT_MATERIAS
          && sscanf(texto, "%u:%6[^:]:%u%n", &mat->codMateria, mat->codCursada, &mat->notaFinal, &leidos) == 3)
    {
        texto += leidos;
        texto += (*texto == ',');   /* saltea la coma separadora si existe */
        mat++;
        mats->cantMaterias++;
    }
}

/* Convierte una linea del lote en un alumno. Devuelve 1 si pudo leer los datos del alumno */
static int parsearAlumno(const char* linea, t_alumnos* alu)
{
    int leidos = 0;

    /* %20[^|] y %3[^|] se corresponden con TAM_APELLIDO/TAM_NOMBRES - 1 y TAM_COD_CARRERA - 1 */
    if(sscanf(linea, "%u|%20[^|]|%20[^|]|%3[^|]|%n",
              &alu->dni, alu->apellido, alu->nombres, alu->cod_carrera, &leidos) != 4)
        return 0;

    alu->materias.cantMaterias = 0;

    if(leidos)  /* leidos queda en 0 si la linea no tiene el '|' final (sin materias) */
        parsearMaterias(linea + leidos, &alu->materias);

    return 1;
}

/* Carga el lote en la lista. Como el lote no tiene orden, se inserta al comienzo (O(1) por alumno) */
int cargarLote(const char* nombreArch, t_lista* l)
{
    FILE* arch = fopen(nombreArch, "rt");
    char linea[TAM_LINEA];
    t_alumnos alu;
    int ret = LOTE_OK;

    if(!arch)
        return LOTE_ERR_ARCHIVO;

    while(ret == LOTE_OK && fgets(linea, sizeof(linea), arch))
    {
        if(parsearAlumno(linea, &alu) && insertarLista(l, &alu, sizeof(alu)) != LISTA_OK)
            ret = LOTE_ERR_MEMORIA;
    }

    fclose(arch);
    return ret;
}
