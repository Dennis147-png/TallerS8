#include <stdio.h>
#include <string.h>
#include "inventario.h"
#include "lectura.h"

void mostrarMenu() {
    printf("\n=== SISTEMA DE OPTIMIZACION DE PRODUCCION ===\n");
    printf("1. Ingresar productos\n");
    printf("2. Mostrar todos los productos\n");
    printf("3. Editar producto\n");
    printf("4. Eliminar producto\n");
    printf("5. Calcular produccion\n");
    printf("6. Verificar viabilidad\n");
    printf("7. Salir\n");
    printf("Seleccione una opcion: ");
}

void ingresarProducto(Producto productos[], int *contador) {
    if (*contador >= MAX_PRODUCTOS) {
        printf("Error: No se pueden ingresar mas productos. Limite alcanzado.\n");
        return;
    }
    
    printf("\n--- INGRESO DE PRODUCTO %d ---\n", *contador + 1);
    
    // Leer nombre del producto
    printf("Nombre del producto: ");
    fgets(productos[*contador].nombre, MAX_NOMBRE, stdin);
    productos[*contador].nombre[strcspn(productos[*contador].nombre, "\n")] = 0;

    productos[*contador].cantidad_demandada = ingresaEntero("Cantidad demandada");
    productos[*contador].tiempo_fabricacion = ingresaFloat("Tiempo de fabricacion por unidad (horas)");
    productos[*contador].recursos_requeridos = ingresaFloat("Recursos requeridos por unidad");
    
    (*contador)++;
    printf("Producto ingresado exitosamente!\n");
}

void mostrarProductos(Producto productos[], int contador) {
    if (contador == 0) {
        printf("No hay productos ingresados.\n");
        return;
    }
    
    printf("\nLISTA DE PRODUCTOS\n");
    for (int i = 0; i < contador; i++) {
        printf("\nProducto %d:\n", i + 1);
        printf("  Nombre: %s\n", productos[i].nombre);
        printf("  Cantidad demandada: %d\n", productos[i].cantidad_demandada);
        printf("  Tiempo fabricacion/unidad: %.2f horas\n", productos[i].tiempo_fabricacion);
        printf("  Recursos requeridos/unidad: %.2f unidades\n", productos[i].recursos_requeridos);
    }
}

int buscarProducto(Producto productos[], int contador, char nombreBuscar[]) {
    for (int i = 0; i < contador; i++) {
        if (strcmp(productos[i].nombre, nombreBuscar) == 0) {
            return i;
        }
    }
    return -1;
}

void editarProducto(Producto productos[], int contador) {
    if (contador == 0) {
        printf("No hay productos para editar.\n");
        return;
    }
    
    char nombreBuscar[MAX_NOMBRE];
    printf("Ingrese el nombre EXACTO del producto a editar: ");
    fgets(nombreBuscar, MAX_NOMBRE, stdin);
    nombreBuscar[strcspn(nombreBuscar, "\n")] = 0;
    
    int indice = buscarProducto(productos, contador, nombreBuscar);
    
    if (indice == -1) {
        printf("Producto no encontrado.\n");
        printf("Recuerde: debe escribir el nombre exactamente como fue ingresado.\n");
        return;
    }
    
    printf("\nEDITANDO PRODUCTO \n");
    printf("Producto actual: %s\n", productos[indice].nombre);
    
    printf("Nuevo nombre (actual: %s): ", productos[indice].nombre);
    char nuevoNombre[MAX_NOMBRE];
    fgets(nuevoNombre, MAX_NOMBRE, stdin);
    nuevoNombre[strcspn(nuevoNombre, "\n")] = 0;
    if (strlen(nuevoNombre) > 0) {
        strcpy(productos[indice].nombre, nuevoNombre);
    }
    
    printf("Nueva cantidad demandada (actual: %d)\n", productos[indice].cantidad_demandada);
    productos[indice].cantidad_demandada = ingresaEntero("Ingrese la nueva cantidad");
    
    printf("Nuevo tiempo de fabricacion (actual: %.2f)\n", productos[indice].tiempo_fabricacion);
    productos[indice].tiempo_fabricacion = ingresaFloat("Ingrese el nuevo tiempo de fabricacion");
    
    printf("Nuevos recursos requeridos (actual: %.2f)\n", productos[indice].recursos_requeridos);
    productos[indice].recursos_requeridos = ingresaFloat("Ingrese los nuevos recursos requeridos");
    
    printf("Producto editado exitosamente!\n");
}

void eliminarProducto(Producto productos[], int *contador) {
    if (*contador == 0) {
        printf("No hay productos para eliminar.\n");
        return;
    }
    
    char nombreBuscar[MAX_NOMBRE];
    printf("Ingrese el nombre EXACTO del producto a eliminar: ");
    fgets(nombreBuscar, MAX_NOMBRE, stdin);
    nombreBuscar[strcspn(nombreBuscar, "\n")] = 0;
    
    int indice = buscarProducto(productos, *contador, nombreBuscar);
    
    if (indice == -1) {
        printf("Producto no encontrado.\n");
        printf("Recuerde: debe escribir el nombre exactamente como fue ingresado.\n");
        return;
    }
    
    printf("Eliminando producto: %s\n", productos[indice].nombre);
    
    for (int i = indice; i < *contador - 1; i++) {
        productos[i] = productos[i + 1];
    }
    
    (*contador)--;
    printf("Producto eliminado exitosamente\n");
}

void calcularProduccion(Producto productos[], int contador) {
    if (contador == 0) {
        printf("No hay productos para calcular\n");
        return;
    }
    
    float tiempoTotal = 0;
    float recursosTotal = 0;
    
    printf("\nCALCULO DE PRODUCCION\n");
    for (int i = 0; i < contador; i++) {
        float tiempoProducto = productos[i].cantidad_demandada * productos[i].tiempo_fabricacion;
        float recursosProducto = productos[i].cantidad_demandada * productos[i].recursos_requeridos;
        
        printf("\nProducto: %s\n", productos[i].nombre);
        printf("  Tiempo requerido: %.2f horas\n", tiempoProducto);
        printf("  Recursos requeridos: %.2f unidades\n", recursosProducto);
        
        tiempoTotal += tiempoProducto;
        recursosTotal += recursosProducto;
    }
    
    printf("\nTOTALES GENERALES\n");
    printf("Tiempo total de fabricacion: %.2f horas\n", tiempoTotal);
    printf("Recursos totales requeridos: %.2f unidades\n", recursosTotal);
}

void verificarViabilidad(Producto productos[], int contador) {
    if (contador == 0) {
        printf("No hay productos para verificar.\n");
        return;
    }
    
    printf("\nVERIFICACION DE VIABILIDAD\n");
    
    
    float tiempoDisponible = ingresaFloat("Ingrese el tiempo de produccion disponible (horas)");
    float recursosDisponibles = ingresaFloat("Ingrese los recursos disponibles (unidades)");
    
    float tiempoTotal = 0;
    float recursosTotal = 0;
    
    for (int i = 0; i < contador; i++) {
        tiempoTotal += productos[i].cantidad_demandada * productos[i].tiempo_fabricacion;
        recursosTotal += productos[i].cantidad_demandada * productos[i].recursos_requeridos;
    }
    
    printf("\nRESULTADOS\n");
    printf("Tiempo requerido: %.2f horas\n", tiempoTotal);
    printf("Tiempo disponible: %.2f horas\n", tiempoDisponible);
    printf("Recursos requeridos: %.2f unidades\n", recursosTotal);
    printf("Recursos disponibles: %.2f unidades\n", recursosDisponibles);
    
    if (tiempoTotal <= tiempoDisponible && recursosTotal <= recursosDisponibles) {
        printf("\nPRODUCCION VIABLE: La fabrica PUEDE cumplir con la demanda.\n");
    } else {
        printf("\nPRODUCCION NO VIABLE: La fabrica NO PUEDE cumplir con la demanda.\n");
        
        if (tiempoTotal > tiempoDisponible) {
            float deficitTiempo = tiempoTotal - tiempoDisponible;
            printf("Deficit de tiempo: %.2f horas\n", deficitTiempo);
        }
        
        if (recursosTotal > recursosDisponibles) {
            float deficitRecursos = recursosTotal - recursosDisponibles;
            printf("Deficit de recursos: %.2f unidades\n", deficitRecursos);
        }
    }
}