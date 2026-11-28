#include <stdio.h>
#include <string.h>
#include "alumno.h"

/* Compara dos enteros sin signo sin riesgo de desborde: devuelve -1, 0 o 1 */
static int compararUnsigned(unsigned a, unsigned b)
{
    return (a > b) - (a < b);
}

/* Compara los promedios (con nota >= notaMinima) de mayor a menor: el mejor promedio va primero */
static int compararPromediosDescendente(const t_alumnos* a, const t_alumnos* b, unsigned notaMinima)
{
    double promA = calcularPromedio(a, notaMinima);
    double promB = calcularPromedio(b, notaMinima);

    return (promA < promB) - (promA > promB);
}

/* Promedio de las notas que cumplen notaMinima; si no hay ninguna devuelve 0 (evita dividir por cero) */
double calcularPromedio(const t_alumnos* alu, unsigned notaMinima)
{
    const t_materia* mat = alu->materias.materias;
    const t_materia* fin = mat + alu->materias.cantMaterias;
    unsigned suma = 0,
             cant = 0;

    while(mat < fin)
    {
        if(mat->notaFinal >= notaMinima)
        {
            suma += mat->notaFinal;
            cant++;
        }
        mat++;
    }

    return cant ? (double)suma / cant : 0.0;
}

/* Criterio 1: DNI ascendente */
int compararPorDni(const void* a, const void* b)
{
    return compararUnsigned(((const t_alumnos*)a)->dni, ((const t_alumnos*)b)->dni);
}

/* Criterio 2: apellido, nombres y DNI */
int compararPorApellidoNombresDni(const void* a, const void* b)
{
    const t_alumnos* alu1 = (const t_alumnos*)a;
    const t_alumnos* alu2 = (const t_alumnos*)b;
    int cmp = strcmp(alu1->apellido, alu2->apellido);

    if(!cmp)
        cmp = strcmp(alu1->nombres, alu2->nombres);

    return cmp ? cmp : compararPorDni(a, b);
}

/* Criterio 3: carrera, apellido, nombres y DNI */
int compararPorCarreraApellidoNombresDni(const void* a, const void* b)
{
    int cmp = strcmp(((const t_alumnos*)a)->cod_carrera, ((const t_alumnos*)b)->cod_carrera);

    return cmp ? cmp : compararPorApellidoNombresDni(a, b);
}

/* Criterio 4: mejor promedio primero (con todas las notas); desempata por DNI */
int compararPorMejorPromedio(const void* a, const void* b)
{
    int cmp = compararPromediosDescendente((const t_alumnos*)a, (const t_alumnos*)b, NOTA_MINIMA);

    return cmp ? cmp : compararPorDni(a, b);
}

/* Criterio 5: carrera y mejor promedio sin contar aplazos; desempata por DNI */
int compararPorCarreraMejorPromedioSinAplazos(const void* a, const void* b)
{
    const t_alumnos* alu1 = (const t_alumnos*)a;
    const t_alumnos* alu2 = (const t_alumnos*)b;
    int cmp = strcmp(alu1->cod_carrera, alu2->cod_carrera);

    if(!cmp)
        cmp = compararPromediosDescendente(alu1, alu2, NOTA_APROBACION);

    return cmp ? cmp : compararPorDni(a, b);
}

/* Muestra el encabezado de la tabla de alumnos */
void mostrarEncabezadoAlumno(void)
{
    printf("%-10s %-12s %-14s %-5s %4s %9s %9s\n",
           "DNI", "APELLIDO", "NOMBRES", "CARR", "MAT", "PROM", "PROM>=4");
}

/* Muestra un alumno con su promedio total y su promedio sin aplazos */
void mostrarAlumno(const void* info, void* param)
{
    const t_alumnos* alu = (const t_alumnos*)info;

    (void)param;
    printf("%-10u %-12s %-14s %-5s %4u %9.2f %9.2f\n",
           alu->dni, alu->apellido, alu->nombres, alu->cod_carrera,
           alu->materias.cantMaterias,
           calcularPromedio(alu, NOTA_MINIMA),
           calcularPromedio(alu, NOTA_APROBACION));
}
