#ifndef INVENTARIO_H
#define INVENTARIO_H

#define MAX_PRODUCTOS 5
#define MAX_NOMBRE 50

typedef struct {
    char nombre[MAX_NOMBRE];
    int cantidad_demandada;
    float tiempo_fabricacion;
    float recursos_requeridos;
} Producto;

// Funciones de gestión de productos
void ingresarProducto(Producto productos[], int *contador);
void mostrarProductos(Producto productos[], int contador);
int buscarProducto(Producto productos[], int contador, char nombreBuscar[]);
void editarProducto(Producto productos[], int contador);
void eliminarProducto(Producto productos[], int *contador);
void calcularProduccion(Producto productos[], int contador);
void verificarViabilidad(Producto productos[], int contador);
void mostrarMenu();

#endif