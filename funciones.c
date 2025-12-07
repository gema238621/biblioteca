#include "funciones.h"

// --- FUNCIONES DE VALIDACION BASICA ---

// Verifica si hay algo mas que espacios
int esSoloEspacios(char *cadena) {
    for (int i = 0; cadena[i] != '\0'; i++) {
        if (!isspace((unsigned char)cadena[i])) {
            return 0; 
        }
    }
    return 1; 
}

// Lee texto de forma segura
void leerCadena(char *cadena, int longitud) {
    int valido = 0;
    do {
        fgets(cadena, longitud, stdin);
        size_t len = strlen(cadena);
        if (len > 0 && cadena[len - 1] == '\n') {
            cadena[len - 1] = '\0';
        }
        
        if (strlen(cadena) == 0 || esSoloEspacios(cadena)) {
            printf("Error: El campo no puede estar vacio. Intente de nuevo: ");
            valido = 0;
        } else {
            valido = 1;
        }
    } while (valido == 0);
}

// Lee enteros de forma robusta
int leerEnteroPositivo() {
    char buffer[100]; 
    int numero = -1;
    int valido = 0;
    
    do {
        fgets(buffer, 100, stdin);
        buffer[strcspn(buffer, "\n")] = 0;

        if (esSoloEspacios(buffer)) {
            printf("Error: Debe ingresar un numero: ");
            continue; 
        }

        if (sscanf(buffer, "%d", &numero) == 1) {
            if (numero >= 0) {
                valido = 1;
            } else {
                printf("Error: El numero debe ser positivo: ");
            }
        } else {
            printf("Error: Entrada invalida (solo numeros): ");
        }
    } while (!valido);
    
    return numero;
}

// --- NUEVAS VALIDACIONES LOGICAS ---

// Valida que el nombre solo tenga letras y espacios
int validarNombreAutor(char *cadena) {
    for (int i = 0; cadena[i] != '\0'; i++) {
        if (!isalpha((unsigned char)cadena[i]) && !isspace((unsigned char)cadena[i])) {
            return 0; // Error: Encontro numero o simbolo
        }
    }
    return 1; // Correcto
}

// Valida que el año sea historica y logicamente posible
int validarAnio() {
    int anio;
    // Obtener año actual del sistema
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    int anioActual = tm.tm_year + 1900; 

    do {
        // leerEnteroPositivo ya maneja la entrada segura
        anio = leerEnteroPositivo();

        if (anio < 1450 || anio > anioActual) {
            printf("Error: El anio debe estar entre 1450 y %d. Intente de nuevo: ", anioActual);
        }
    } while (anio < 1450 || anio > anioActual);

    return anio;
}


// --- LOGICA PRINCIPAL ---

void registrarLibro(Libro biblioteca[], int *cantidad) {
    if (*cantidad >= MAX_LIBROS) {
        printf("\nError: La biblioteca esta llena.\n");
        return;
    }

    printf("\n--- Registrar Nuevo Libro ---\n");
    Libro nuevoLibro;
    
    // 1. Validacion ID Unico
    int idDuplicado;
    do {
        idDuplicado = 0;
        printf("Ingrese ID del libro: ");
        nuevoLibro.id = leerEnteroPositivo();

        for (int i = 0; i < *cantidad; i++) {
            if (biblioteca[i].id == nuevoLibro.id) {
                printf("Error: ID duplicado.\n");
                idDuplicado = 1;
            }
        }
    } while (idDuplicado == 1);

    printf("Ingrese Titulo: ");
    leerCadena(nuevoLibro.titulo, 100);

    // 2. Validacion Autor (Solo letras)
    int autorValido = 0;
    do {
        printf("Ingrese Autor: ");
        leerCadena(nuevoLibro.autor, 50);
        
        if (validarNombreAutor(nuevoLibro.autor)) {
            autorValido = 1;
        } else {
            printf("Error: El nombre contiene numeros o simbolos invalidos.\n");
        }
    } while (autorValido == 0);

    // 3. Validacion Año (Logica de tiempo)
    printf("Ingrese Anio de publicacion: "); 
    nuevoLibro.anio = validarAnio(); // Usamos la nueva funcion

    strcpy(nuevoLibro.estado, "Disponible");

    biblioteca[*cantidad] = nuevoLibro;
    (*cantidad)++; 
    printf("Libro registrado con exito.\n");
}

void mostrarLibros(Libro biblioteca[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }
    printf("\n--- Lista de Libros ---\n");
    printf("ID\t| Titulo\t\t| Autor\t\t| Anio  | Estado\n");
    printf("-------------------------------------------------------------------\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%d\t| %-15s\t| %-10s\t| %d | %s\n", 
               biblioteca[i].id, biblioteca[i].titulo, biblioteca[i].autor, 
               biblioteca[i].anio, biblioteca[i].estado);
    }
}

void buscarLibro(Libro biblioteca[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros para buscar.\n");
        return;
    }
    printf("\nBuscar por: 1. ID | 2. Titulo: ");
    int opcion = leerEnteroPositivo();
    int encontrado = 0;

    if (opcion == 1) {
        printf("Ingrese ID: ");
        int idBusq = leerEnteroPositivo();
        for (int i = 0; i < cantidad; i++) {
            if (biblioteca[i].id == idBusq) {
                printf("Encontrado: %s, %s, %d, %s\n", 
                       biblioteca[i].titulo, biblioteca[i].autor, biblioteca[i].anio, biblioteca[i].estado);
                encontrado = 1;
                break;
            }
        }
    } else if (opcion == 2) {
        char tituloBusq[100];
        printf("Ingrese Titulo: ");
        leerCadena(tituloBusq, 100);
        for (int i = 0; i < cantidad; i++) {
            if (strcmp(biblioteca[i].titulo, tituloBusq) == 0) {
                printf("Encontrado (ID %d): %s, %d, %s\n", 
                       biblioteca[i].id, biblioteca[i].autor, biblioteca[i].anio, biblioteca[i].estado);
                encontrado = 1;
            }
        }
    }
    if (!encontrado) printf("No se encontro el libro.\n");
}

// 4. Actualizacion con Logica de Negocio (Prestar vs Devolver)
void actualizarEstado(Libro biblioteca[], int cantidad) {
    printf("\n--- Gestion de Prestamos ---\n");
    printf("Ingrese ID del libro: ");
    int idBusq = leerEnteroPositivo();
    
    int index = -1;
    for (int i = 0; i < cantidad; i++) {
        if (biblioteca[i].id == idBusq) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Libro no encontrado.\n");
        return;
    }

    printf("Libro: %s | Estado actual: %s\n", biblioteca[index].titulo, biblioteca[index].estado);
    printf("Seleccione accion:\n1. Prestar Libro\n2. Devolver Libro\n3. Cancelar\nOpcion: ");
    
    int accion = leerEnteroPositivo();

    if (accion == 1) { // Prestar
        if (strcmp(biblioteca[index].estado, "Prestado") == 0) {
            printf("ERROR: El libro YA esta prestado. No se puede prestar de nuevo.\n");
        } else {
            strcpy(biblioteca[index].estado, "Prestado");
            printf("EXITO: Libro marcado como Prestado.\n");
        }
    } else if (accion == 2) { // Devolver
        if (strcmp(biblioteca[index].estado, "Disponible") == 0) {
            printf("ERROR: El libro YA esta disponible. No se puede devolver.\n");
        } else {
            strcpy(biblioteca[index].estado, "Disponible");
            printf("EXITO: Libro marcado como Disponible.\n");
        }
    } else {
        printf("Operacion cancelada.\n");
    }
}

void eliminarLibro(Libro biblioteca[], int *cantidad) {
    printf("\n--- Eliminar Libro ---\n");
    printf("Ingrese ID a eliminar: ");
    int idBusq = leerEnteroPositivo();
    
    int posicion = -1;
    for (int i = 0; i < *cantidad; i++) {
        if (biblioteca[i].id == idBusq) {
            posicion = i;
            break;
        }
    }

    if (posicion == -1) {
        printf("Libro no encontrado.\n");
    } else {
        for (int i = posicion; i < *cantidad - 1; i++) {
            biblioteca[i] = biblioteca[i + 1];
        }
        (*cantidad)--;
        printf("Libro eliminado.\n");
    }
}