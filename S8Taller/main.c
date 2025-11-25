#include <stdio.h>
#include "inventario.h"
#include "lectura.h"

int main() {
    Producto productos[MAX_PRODUCTOS];
    int contadorProductos = 0;
    int opcion;

    printf("Fabrica de Componentes Electronicos\n");

    do {
        mostrarMenu();
        opcion = ingresoEntre("Seleccione una opcion", 1, 7);

        switch (opcion) {
            case 1:
                ingresarProducto(productos, &contadorProductos);
                break;
            case 2:
                mostrarProductos(productos, contadorProductos);
                break;
            case 3:
                editarProducto(productos, contadorProductos);
                break;
            case 4:
                eliminarProducto(productos, &contadorProductos);
                break;
            case 5:
                calcularProduccion(productos, contadorProductos);
                break;
            case 6:
                verificarViabilidad(productos, contadorProductos);
                break;
            case 7:
                printf("Saliendo del sistema...\n");
                break;
        }
        
    } while (opcion != 7);
    
    printf("Gracias por usar el sistema!\n");
    return 0;
}