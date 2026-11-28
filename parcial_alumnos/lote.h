#ifndef LOTE_H_INCLUDED
#define LOTE_H_INCLUDED

#include "lista.h"

#define LOTE_OK             0
#define LOTE_ERR_ARCHIVO    1
#define LOTE_ERR_MEMORIA    2

/* Carga en la lista los alumnos de un archivo de texto con una linea por alumno:
   dni|apellido|nombres|codCarrera|codMateria:codCursada:nota,codMateria:codCursada:nota,...
   Las lineas con formato invalido se ignoran. */
int cargarLote(const char* nombreArch, t_lista* l);

#endif // LOTE_H_INCLUDED
