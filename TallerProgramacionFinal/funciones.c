#include <stdio.h>
#define MAXProductos 10
#define MAXNOMBRE 50

char nombresProductos[MAXProductos][MAXNOMBRE] = {0};
float precios[MAXProductos] = {0.0f};
int contProductos = 0;

// LEE UN ENTERO VALIDADO SACADO DE ARCHIVO LECTURAS.C
int leerEnteroValidado(const char mensaje[], int min, int max) {
    int valor;
    int valido = 0;   
    while (valido == 0) {

        printf("%s", mensaje);

        if (scanf("%d", &valor) == 1) {

            if (valor >= min && valor <= max) {
                valido = 1;   
            } else {
                printf("\nDebe estar entre %d y %d.\n", min, max);
            }
        } else {
            printf("\nEntrada no valida. Debe ingresar un numero.\n");
        }
        while (getchar() != '\n');  
    }
    return valor;
}


// OPCIÓN 1: INGRESAR PRODUCTO
int ingresar_datos() {

    if (contProductos >= MAXProductos) {
        printf("\nInventario lleno. El maximo es: %d productos.\n", MAXProductos);
        return contProductos;
    }

    printf("\n--- Ingresar Nuevo Producto #%d ---\n", contProductos + 1);

    printf("Nombre del producto: ");
    if (scanf("%49s", nombresProductos[contProductos]) != 1) { 
        while (getchar() != '\n');
        printf("Error al leer el nombre.\n");
        return contProductos;
    }

    printf("Precio de %s: ", nombresProductos[contProductos]);
    if (scanf("%f", &precios[contProductos]) != 1) {
        while (getchar() != '\n');
        printf("Error al leer el precio.\n");
        return contProductos;
    }

    contProductos++;
    printf("Producto agregado con exito.\n");

    return contProductos;
}

// OPCIÓN 2: CALCULAR PRECIO TOTAL
void calcular_total() {
    if (contProductos == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }

    float total = 0;
    for (int i = 0; i < contProductos; i++)
        total += precios[i];

    printf("\nPrecio total del inventario: %.2f\n", total);
}

// OPCIÓN 3: ENCONTRAR PRODUCTO CARO Y BARATO
void encontrar_caro_barato() {
    if (contProductos == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }

    int caro = 0, barato = 0;

    for (int i = 1; i < contProductos; i++) {
        if (precios[i] > precios[caro]) caro = i;
        if (precios[i] < precios[barato]) barato = i;
    }

    printf("\nProducto mas caro: %s (%.2f)\n", nombresProductos[caro], precios[caro]);
    printf("Producto mas barato: %s (%.2f)\n", nombresProductos[barato], precios[barato]);
}

// OPCIÓN 4: PROMEDIO DE PRECIOS
void calcular_promedio() {
    if (contProductos == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }

    float suma = 0;
    for (int i = 0; i < contProductos; i++)
        suma += precios[i];

    printf("\nPrecio promedio: %.2f\n", suma / contProductos);
}

// OPCIÓN 5: BUSCAR PRODUCTO
void buscar_producto() {

    if (contProductos == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }

    char buscado[MAXNOMBRE];
    printf("\nIngrese el nombre del producto a buscar: ");
    scanf("%49s", buscado);

    int encontrado = 0;

    for (int i = 0; i < contProductos; i++) {

        int j = 0;
        while (nombresProductos[i][j] == buscado[j] && nombresProductos[i][j] != '\0' && buscado[j] != '\0') {
            j++;
        }

        if (nombresProductos[i][j] == '\0' && buscado[j] == '\0') {
            printf("\nProducto encontrado: %s su precio es: %.2f\n",
                   nombresProductos[i], precios[i]);
            encontrado = 1;
            break;
        }
    }

    if (encontrado==0){
        printf("\nProducto no encontrado.\n");
    }
}
