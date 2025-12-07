#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h> // Para atoi, system, etc.
#include <ctype.h>  // Para isalpha, isspace
#include <time.h>   // Para validar el año actual

#define MAX_LIBROS 10

typedef struct {
    int id;
    char titulo[100];
    char autor[50];
    int anio;
    char estado[15];
} Libro;

// --- Funciones de Utilidad y Validacion ---
void limpiarBuffer();
int leerEnteroPositivo();
void leerCadena(char *cadena, int longitud);
int esSoloEspacios(char *cadena);

// Nuevas validaciones especificas
int validarNombreAutor(char *cadena);
int validarAnio();

// --- Funciones Principales del Sistema ---
void registrarLibro(Libro biblioteca[], int *cantidad);
void mostrarLibros(Libro biblioteca[], int cantidad);
void buscarLibro(Libro biblioteca[], int cantidad);
void actualizarEstado(Libro biblioteca[], int cantidad);
void eliminarLibro(Libro biblioteca[], int *cantidad);

#endif