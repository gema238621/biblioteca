#include <stdio.h>
#include "funciones.h"

int main() {
    Libro biblioteca[MAX_LIBROS];
    int cantidadLibros = 0; 
    int opcion = 0;

    printf("BIENVENIDO AL SISTEMA DE GESTION DE BIBLIOTECA\n");

    do {
        printf("\n======= MENU =======\n");
        printf("1. Registrar Libro\n");
        printf("2. Mostrar Lista de Libros\n");
        printf("3. Buscar Libro\n");
        printf("4. Gestionar Prestamos\n"); 
        printf("5. Eliminar Libro\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        
        opcion = leerEnteroPositivo();

        switch (opcion) {
            case 1:
                registrarLibro(biblioteca, &cantidadLibros);
                break;
            case 2:
                mostrarLibros(biblioteca, cantidadLibros);
                break;
            case 3:
                buscarLibro(biblioteca, cantidadLibros);
                break;
            case 4:
                actualizarEstado(biblioteca, cantidadLibros);
                break;
            case 5:
                eliminarLibro(biblioteca, &cantidadLibros);
                break;
            case 6:
                printf("Saliendo del programa...\n");
                break;
            default:
                printf("Opcion invalida. Intente de nuevo.\n");
        }
    } while (opcion != 6);

    return 0;
}