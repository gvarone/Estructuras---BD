#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NOMBRE 50
#define MAX_USUARIO 30
#define MAX_USUARIOS 100

typedef struct Trabajo {
    int id;
    char documento[MAX_NOMBRE];
    int paginas;
    struct Trabajo *siguiente;
    int usuarioID;
} Trabajo;

typedef struct Usuario {
    int id;
    char nombre[MAX_USUARIO];
} Usuario;

typedef struct {
    Trabajo *frente;   
    Trabajo *final;   
    int contador;       
} Cola;

int menu();
void inicializarCola(Cola *cola);
Usuario* buscarUsuario(Usuario usuarios[], int cantidad, int id);
void agregarTrabajo(Cola *cola, Usuario usuarios[], int *cantidadUsuarios);
void imprimirSiguiente(Cola *cola);
void mostrarPendientes(Cola cola); 
void buscarPorTrabajoID(Cola cola, int id);
void mostrarPendientesPorUsuarioID(Cola cola, int id);
void eliminarTrabajosPorUsuario(Cola *cola, int id);
void vaciarCola(Cola *cola);


int main(){
    Cola cola;
    inicializarCola(&cola);
    Usuario usuarios[MAX_USUARIOS];
    int cantidadUsuarios = 0;
    int op;
    int trabajoID;
    int usuarioID; 
    
    //Usuarios TEST
    usuarios[0].id = 1; 
    strcpy(usuarios[0].nombre, "Guido");
    usuarios[1].id = 2; 
    strcpy(usuarios[1].nombre, "Diego");
    cantidadUsuarios = 2;

    do {
        op = menu(); 
        switch (op) {
            case 1:
                agregarTrabajo(&cola, usuarios, &cantidadUsuarios);
                break;
            case 2:
                imprimirSiguiente(&cola);
                break;
            case 3:
                mostrarPendientes(cola);
                break;
            case 4:
                printf("Ingrese el ID del trabajo a buscar: ");
                scanf("%d", &trabajoID);
                buscarPorTrabajoID(cola, trabajoID);
                break;
            case 5:
                printf("Ingrese el ID del usuario: ");
                scanf("%d", &usuarioID);
                mostrarPendientesPorUsuarioID(cola, usuarioID);
                break;
            case 6:
                printf("Ingrese el ID del usuario cuyos trabajos desea eliminar: ");
                scanf("%d", &usuarioID);
                eliminarTrabajosPorUsuario(&cola, usuarioID);
                break;
            case 7:
                vaciarCola(&cola);
                printf("Cola vaciada correctamente.\n");
                break;
            case 8:
                vaciarCola(&cola);
                printf("Saliendo del programa...\n");
                break;
            default:
                printf("Opcion invalida, intente nuevamente.\n");
        }
    } while(op != 8);
    return 0;
}

// CORRECCIÓN: Ajustado para que coincida con el prototipo (eliminado Usuario u) y usando -> correctamente
void inicializarCola(Cola *c) {
    c->frente = NULL;
    c->final = NULL;
    c->contador = 0;
}

int menu() {
    int opcion;
    printf("\n===== SISTEMA DE COLA DE IMPRESION =====\n");
    printf("1. Agregar nuevo trabajo de impresion\n");
    printf("2. Imprimir siguiente documento\n");
    printf("3. Mostrar trabajos pendientes\n");
    printf("4. Buscar trabajo por ID\n");
    printf("5. Mostrar trabajos pendientes de un usuario\n");
    printf("6. Eliminar trabajos de un usuario\n");
    printf("7. Vaciar cola de impresion\n");
    printf("8. Salir\n");
    printf("==========================================\n");
    printf("Ingrese una opcion: ");
    while (scanf("%d", &opcion) != 1) {
        printf("Entrada invalida. Ingrese un numero (1-8): ");
        while (getchar() != '\n');
    }
    return opcion;
}

Usuario* buscarUsuario(Usuario usuarios[], int cantidad, int id) {
    for (int i = 0; i < cantidad; i++) {
        if (usuarios[i].id == id) {
            return &usuarios[i];
        }
    }
    return NULL;  
}

void agregarTrabajo(Cola *c, Usuario usuarios[], int *cantidadUsuarios) {
    Trabajo *nuevo = (Trabajo *) malloc(sizeof(Trabajo));
    int uID; 
    
    if (nuevo == NULL) {
        printf("Error: no hay memoria disponible.\n");
        return;
    }
    
    printf("Ingrese el ID del usuario que envia el trabajo: ");
    while (scanf("%d", &uID) != 1) {
        printf("ID invalido. Ingrese un numero: ");
        while (getchar() != '\n');
    }

    Usuario *usuario = buscarUsuario(usuarios, *cantidadUsuarios, uID);
    if (usuario == NULL) {
        printf("Error: El usuario con ID %d no existe.\n", uID);
        free(nuevo);
        return;
    }
    
    nuevo->usuarioID = uID;

    static int contadorID = 1;
    nuevo->id = contadorID;
    contadorID++;
    
    printf("Ingrese el nombre del documento: ");
    scanf(" %49[^\n]", nuevo->documento); 

    printf("Ingrese la cantidad de paginas: ");
    while (scanf("%d", &nuevo->paginas) != 1 || nuevo->paginas <= 0) {
        printf("Cantidad invalida. Ingrese un numero mayor a 0: ");
        while (getchar() != '\n'); 
    }
    nuevo->siguiente = NULL;
    if (c->frente == NULL) {
        c->frente = nuevo;
        c->final = nuevo;
    } else {
        c->final->siguiente = nuevo;
        c->final = nuevo;
    }

    c->contador++;
    printf("Trabajo agregado correctamente con ID %d.\n", nuevo->id);
}


void imprimirSiguiente(Cola *c) {
    if (c->frente == NULL) {
        printf("No hay trabajos pendientes en la cola.\n");
        return;
    }
    Trabajo *temp = c->frente;
    printf("Imprimiendo: [ID: %d] %s (%d pags) - Usuario ID: %d\n", temp->id, temp->documento, temp->paginas, temp->usuarioID);
    
    c->frente = c->frente->siguiente;
    if (c->frente == NULL) {
        c->final = NULL;
    }
    free(temp);
    c->contador--;
}

void mostrarPendientes(Cola c) {
    if (c.frente == NULL) {
        printf("La cola esta vacia.\n");
        return;
    }
    Trabajo *actual = c.frente;
    printf("\n--- Trabajos en Cola (%d en total) ---\n", c.contador);
    while (actual != NULL) {
        printf("ID: %d | Doc: %s | Pags: %d | Usuario ID: %d\n", actual->id, actual->documento, actual->paginas, actual->usuarioID);
        actual = actual->siguiente;
    }
}

void buscarPorTrabajoID(Cola c, int id) {
    Trabajo *actual = c.frente;
    while (actual != NULL) {
        if (actual->id == id) {
            printf("Trabajo encontrado: ID %d | %s | %d pags.\n", actual->id, actual->documento, actual->paginas);
            return;
        }
        actual = actual->siguiente;
    }
    printf("No se encontro ningun trabajo con ID %d.\n", id);
}

void mostrarPendientesPorUsuarioID(Cola c, int id) {
    Trabajo *actual = c.frente;
    int encontrados = 0;
    while (actual != NULL) {
        if (actual->usuarioID == id) {
            printf("ID: %d | Doc: %s | Pags: %d\n", actual->id, actual->documento, actual->paginas);
            encontrados++;
        }
        actual = actual->siguiente;
    }
    if (encontrados == 0) printf("No hay trabajos pendientes para el usuario %d.\n", id);
}

void eliminarTrabajosPorUsuario(Cola *c, int id) {
    Trabajo *actual = c->frente;
    Trabajo *anterior = NULL;
    int eliminados = 0;

    while (actual != NULL) {
        if (actual->usuarioID == id) {
            Trabajo *eliminar = actual;
            if (anterior == NULL) { 
                c->frente = actual->siguiente;
                actual = c->frente;
            } else {
                anterior->siguiente = actual->siguiente;
                actual = anterior->siguiente;
            }
            if (eliminar == c->final) {
                c->final = anterior;
            }
            free(eliminar);
            c->contador--;
            eliminados++;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
    printf("Se eliminaron %d trabajos del usuario %d.\n", eliminados, id);
}

void vaciarCola(Cola *c) {
    Trabajo *actual = c->frente;
    while (actual != NULL) {
        Trabajo *siguiente = actual->siguiente;
        free(actual);
        actual = siguiente;
    }
    c->frente = NULL;
    c->final = NULL;
    c->contador = 0;
}