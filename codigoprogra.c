#include <stdio.h>
#include <string.h>

#define MAX 5
#define NOMBRE_LEN 50

/* Prototipos */
void ingresarProductos(char (*nombres)[NOMBRE_LEN], int *cantidades, float *tiempos, int *recursos, int n);
void mostrarProductos(char (*nombres)[NOMBRE_LEN], int *cantidades, float *tiempos, int *recursos, int n);
int buscarProducto(char (*nombres)[NOMBRE_LEN], int n, const char *buscado);
void editarProducto(char (*nombres)[NOMBRE_LEN], int *cantidades, float *tiempos, int *recursos, int n);
void eliminarProducto(char (*nombres)[NOMBRE_LEN], int *cantidades, float *tiempos, int *recursos, int *n);
float calcularTiempoTotal(int *cantidades, float *tiempos, int n);
int calcularRecursosTotales(int *cantidades, int *recursos, int n);
void verificarCapacidad(float tiempoTotal, int recursosTotales, float tiempoDisp, int recursosDisp);


int leerEnteroPositivo();
float leerFloatPositivo();

int main(void) {
    char nombres[MAX][NOMBRE_LEN];
    int cantidades[MAX] = {0};
    float tiempos[MAX] = {0.0f};
    int recursos[MAX] = {0};
    int n = MAX;

    int opcion;
    float tiempoDisponible;
    int recursosDisponibles;

    do {
        printf("\n MENU \n");
        printf("1. Ingresar productos\n");
        printf("2. Mostrar productos\n");
        printf("3. Editar producto\n");
        printf("4. Eliminar producto\n");
        printf("5. Calcular tiempo y recursos\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Entrada inválida. Intente de nuevo.\n");
            fflush(stdin);
            opcion = 0;
            continue;
        }

        switch (opcion) {
            case 1:
                ingresarProductos(nombres, cantidades, tiempos, recursos, n);
                break;

            case 2:
                mostrarProductos(nombres, cantidades, tiempos, recursos, n);
                break;

            case 3:
                editarProducto(nombres, cantidades, tiempos, recursos, n);
                break;

            case 4:
                eliminarProducto(nombres, cantidades, tiempos, recursos, &n);
                break;

            case 5: {
                float tiempoTotal = calcularTiempoTotal(cantidades, tiempos, n);
                int recursosTotales = calcularRecursosTotales(cantidades, recursos, n);

                printf("\nIngrese el tiempo TOTAL disponible en la fabrica: ");
                tiempoDisponible = leerFloatPositivo();

                printf("Ingrese los recursos TOTALES disponibles: ");
                recursosDisponibles = leerEnteroPositivo();

                verificarCapacidad(tiempoTotal, recursosTotales, tiempoDisponible, recursosDisponibles);
                break;
            }

            case 6:
                printf("Saliendo del programa :)\n");
                break;

            default:
                printf("Opción inválida\n");
        }
    } while (opcion != 6);

    return 0;
}



int leerEnteroPositivo() {
    int x;
    while (1) {
        if (scanf("%d", &x) != 1 || x < 0) {
            printf("Solo valores enteros positivo porfavor: ");
            fflush(stdin);
        } else break;
    }
    return x;
}

float leerFloatPositivo() {
    float x;
    while (1) {
        if (scanf("%f", &x) != 1 || x < 0) {
            printf("Solo valores enteros positivo porfavor: ");
            fflush(stdin);
        } else break;
    }
    return x;
}


void ingresarProductos(char (*nombres)[NOMBRE_LEN], int *cantidades, float *tiempos, int *recursos, int n) {
    printf("\nINGRESO DE PRODUCTOS\n");

    for (int i = 0; i < n; ++i) {
        printf("Nombre del producto %d: ", i + 1);
        scanf(" %[^\n]", nombres[i]);

        while (strlen(nombres[i]) == 0) {
            printf("El nombre no puede estar vacío. Ingréselo nuevamente: ");
            scanf(" %[^\n]", nombres[i]);
        }

        printf("Cantidad demandada: ");
        *(cantidades + i) = leerEnteroPositivo();

        printf("Tiempo por unidad: ");
        *(tiempos + i) = leerFloatPositivo();

        printf("Recursos por unidad: ");
        *(recursos + i) = leerEnteroPositivo();

        printf("---------------------------\n");
    }
}

void mostrarProductos(char (*nombres)[NOMBRE_LEN], int *cantidades, float *tiempos, int *recursos, int n) {
    printf("\n LISTADO DE PRODUCTOS \n");

    if (n == 0) {
        printf("No hay productos registrados.\n");
        return;
    }

    for (int i = 0; i < n; ++i) {
        printf("Producto %d: %s\n", i + 1, nombres[i]);
        printf("  Cantidad: %d\n", *(cantidades + i));
        printf("  Tiempo/unidad: %.2f\n", *(tiempos + i));
        printf("  Recursos/unidad: %d\n", *(recursos + i));
        printf("---------------------------\n");
    }
}

int buscarProducto(char (*nombres)[NOMBRE_LEN], int n, const char *buscado) {
    for (int i = 0; i < n; ++i) {
        if (strcmp(nombres[i], buscado) == 0) return i;
    }
    return -1;
}

void editarProducto(char (*nombres)[NOMBRE_LEN], int *cantidades, float *tiempos, int *recursos, int n) {
    if (n == 0) {
        printf("No hay productos para editar.\n");
        return;
    }

    char buscado[NOMBRE_LEN];
    printf("\nIngrese el nombre del producto a editar: ");
    scanf(" %[^\n]", buscado);

    int pos = buscarProducto(nombres, n, buscado);
    if (pos == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    printf("Nuevo nombre: ");
    scanf(" %[^\n]", nombres[pos]);

    printf("Nueva cantidad: ");
    *(cantidades + pos) = leerEnteroPositivo();

    printf("Nuevo tiempo por unidad: ");
    *(tiempos + pos) = leerFloatPositivo();

    printf("Nuevos recursos por unidad: ");
    *(recursos + pos) = leerEnteroPositivo();

    printf("Producto actualizado.\n");
}

void eliminarProducto(char (*nombres)[NOMBRE_LEN], int *cantidades, float *tiempos, int *recursos, int *n) {
    if (*n == 0) {
        printf("No hay productos para eliminar.\n");
        return;
    }

    char buscado[NOMBRE_LEN];
    printf("\nIngrese el nombre del producto a eliminar: ");
    scanf(" %[^\n]", buscado);

    int pos = buscarProducto(nombres, *n, buscado);
    if (pos == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    for (int i = pos; i < (*n) - 1; ++i) {
        strcpy(nombres[i], nombres[i + 1]);
        *(cantidades + i) = *(cantidades + i + 1);
        *(tiempos + i) = *(tiempos + i + 1);
        *(recursos + i) = *(recursos + i + 1);
    }

    (*n)--;
    printf("Producto eliminado con éxito.\n");
}

float calcularTiempoTotal(int *cantidades, float *tiempos, int n) {
    float total = 0;
    for (int i = 0; i < n; i++)
        total += (*(cantidades + i)) * (*(tiempos + i));
    return total;
}

int calcularRecursosTotales(int *cantidades, int *recursos, int n) {
    int total = 0;
    for (int i = 0; i < n; i++)
        total += (*(cantidades + i)) * (*(recursos + i));
    return total;
}

void verificarCapacidad(float tiempoTotal, int recursosTotales, float tiempoDisp, int recursosDisp) {
    printf("\n===== RESULTADOS =====\n");
    printf("Tiempo total requerido: %.2f\n", tiempoTotal);
    printf("Recursos totales requeridos: %d\n", recursosTotales);

    if (tiempoTotal <= tiempoDisp && recursosTotales <= recursosDisp) {
        printf("La fábrica SÍ puede cumplir con la demanda.\n");
    } else {
        printf("La fábrica NO puede cumplir con la demanda.\n");
    }
}
