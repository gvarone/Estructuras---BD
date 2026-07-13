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
int generarCodigo(Cola cola);
void inicializarCola(Cola *cola);
void agregarTrabajo(Cola *cola, Usuario usuarios, int*);
void imprimirSiguiente(Cola *cola);
void mostrarPendientes(Cola *cola);
void buscarPorTrabajoID(Cola *cola, int);
void mostrarPendientesPorUsuarioID(Cola *cola, int);
void eliminarTrabajosPorUsuario(Cola *cola, int);
void vaciarCola(Cola *cola);


int main(){
    Cola cola;
    inicializarCola(&cola);
    Usuario usuarios[MAX_USUARIOS];
    int cantidadUsuarios = 0;
    int op;
    int trabajoID;
    do{
        int op = menu();
        switch (opcion) {
            case 1:
                agregarTrabajo(&cola, usuarios[], &cantidadUsuarios);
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
    } while(opcion != 8);
    return 0;
}

void inicializarCola(Cola *c, Usuario u) {
    c.frente = NULL;
    c.final = NULL;
    c.contador = 0;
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
    int usuarioID
    if (nuevo == NULL) {
        printf("Error: no hay memoria disponible.\n");
        return;
    }
    static int contadorID = 1;
    nuevo.id = contadorID;
    contadorID++;
    printf("Ingrese el nombre del documento: ");
    scanf(" %49[^\n]", nuevo.documento);

    printf("Ingrese la cantidad de paginas: ");
    while (scanf("%d", &nuevo->paginas) != 1 || nuevo->paginas <= 0) {
        printf("Cantidad invalida. Ingrese un numero mayor a 0: ");
        while (getchar() != '\n'); // limpiar buffer
    }
    Usuario *usuario = buscarUsuario(usuarios);
    printf("Ingrese el ID del usuario que envia el trabajo: ");
    while (scanf("%d", &nuevo->usuarioID) != 1) {
        printf("ID invalido. Ingrese un numero: ");
        while (getchar() != '\n');
    }

    nuevo->siguiente = NULL;

    if (cola->frente == NULL) {
        cola->frente = nuevo;
        cola->final = nuevo;
    } else {
        cola->final->siguiente = nuevo;
        cola->final = nuevo;
    }

    cola->contador++;

    printf("Trabajo agregado correctamente con ID %d.\n", nuevo->id);
}

/*
 int id;
    char documento[MAX_NOMBRE];
    int paginas;
    struct Trabajo *siguiente;
    int usuarioID;
*/