#ifndef ALUMNO_H_INCLUDED
#define ALUMNO_H_INCLUDED

#define TAM_APELLIDO        21
#define TAM_NOMBRES         21
#define TAM_COD_CARRERA     4
#define TAM_COD_CURSADA     7
#define CANT_MATERIAS       50

#define NOTA_MINIMA         1   /* Nota mas baja posible: cuenta todas las materias */
#define NOTA_APROBACION     4   /* Nota minima para no considerar la materia un aplazo */

typedef struct
{
    unsigned codMateria;
    char codCursada[TAM_COD_CURSADA];
    unsigned notaFinal;
}t_materia;

typedef struct
{
     t_materia materias[CANT_MATERIAS];
     unsigned cantMaterias;
}t_materias;

typedef struct
{
    unsigned dni;
    char apellido[TAM_APELLIDO];
    char nombres[TAM_NOMBRES];
    char cod_carrera[TAM_COD_CARRERA];
    t_materias materias;
}t_alumnos;

/* Promedio de las materias con nota >= notaMinima (0 si no hay ninguna) */
double calcularPromedio(const t_alumnos* alu, unsigned notaMinima);

/* Criterios de comparacion, compatibles con t_cmp de la lista */
int compararPorDni(const void* a, const void* b);
int compararPorApellidoNombresDni(const void* a, const void* b);
int compararPorCarreraApellidoNombresDni(const void* a, const void* b);
int compararPorMejorPromedio(const void* a, const void* b);
int compararPorCarreraMejorPromedioSinAplazos(const void* a, const void* b);

/* Muestra por pantalla (compatible con t_accion de la lista) */
void mostrarEncabezadoAlumno(void);
void mostrarAlumno(const void* info, void* param);

#endif // ALUMNO_H_INCLUDED
