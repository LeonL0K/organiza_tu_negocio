#include <iostream>
#include <limits>
#include <string>
#include "Inventario.h"
#include "Colores.h"

using namespace std;

// Prototipos de funciones auxiliares (para mantener el main limpio)
void mostrarMenu();
void configurarNegocio(Inventario& inv);
void gestionarProductos(Inventario& inv);
void realizarVenta(Inventario& inv);

int main() {
    Inventario inventario;
    int opcion;

    //Si es la primera vez, configurar el negocio
    if (inventario.getNombreNegocio().empty()) {
        cout << "\nParece que es la primera vez que usas el sistema." << endl;
        configurarNegocio(inventario);
    } else {
        cout << "\nBienvenido a " << inventario.getNombreNegocio() << "!" << endl;
        inventario.mostrarProductosConStockBajo();
    }

    do {
        mostrarMenu();
        cout << "Elige una opcion: ";
        cin >> opcion;

        // Limpiar el búfer de entrada después de leer el número
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (opcion) {
            case 1:
                gestionarProductos(inventario);
                break;
            case 2:
                realizarVenta(inventario);
                break;
            case 3:
                inventario.listarProductos();
                break;
            case 4:
                cout << "Buscar producto por nombre." << endl;
                {
                    string nombre;
                    cout << "Nombre a buscar: ";
                    getline(cin, nombre);
                    inventario.buscarProductoPorNombre(nombre);
                }
                break;
            case 5:
                cout << "Guardando datos..." << endl;
                inventario.guardarEnArchivo();
                break;
            case 6:
                inventario.mostrarProductosConStockBajo();
                break;
            case 7: { // Ordenar productos
    int subOpcion;
    cout << "\n\tORDENAR PRODUCTOS" << endl;
    cout << "1. Ordenar alfabéticamente (A-Z)" << endl;
    cout << "2. Ordenar por precio (menor a mayor)" << endl;
    cout << "3. Volver al menu principal" << endl;
    cout << "Elige: ";
    cin >> subOpcion;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (subOpcion) {
        case 1:
            inventario.ordenarProductosPorNombre();
            break;
        case 2:
            inventario.ordenarProductosPorPrecio();
            break;
        case 3:
            cout << "Volviendo..." << endl;
            break;
        default:
            cout << ROJO << "Opcion no valida." << RESET << endl;
    }
    break;
    }
        case 8:
    inventario.mostrarHistorialVentas();
    break;
        case 9:
                cout << "Saliendo del sistema. ¡Hasta luego!" << endl;
                inventario.guardarEnArchivo(); // Guardar antes de salir
                return 0;

            default:
                cout << "Opcion no valida. Intenta de nuevo." << endl;
        }

    } while(opcion != 9);

}

//Funciones auxiliares

void mostrarMenu() {
    cout << "\n\tMENU PRINCIPAL" << endl;
    cout << "1. Gestionar productos (agregar/eliminar)" << endl;
    cout << "2. Realizar venta" << endl;
    cout << "3. Ver todos los productos" << endl;
    cout << "4. Buscar producto por nombre" << endl;
    cout << "5. Guardar datos manualmente" << endl;
    cout << "6. Ver productos con stock bajo" << endl;
    cout << "7. Ordenar productos" << endl;
    cout << "8. Ver historial de ventas"<<endl;
    cout << "9. Salir" <<endl;
}

void configurarNegocio(Inventario& inv) {
    string nombre;
    cout << "Ingresa el nombre de tu negocio: ";
    getline(cin, nombre);
    inv.setNombreNegocio(nombre);
    cout << "Negocio registrado como: " << inv.getNombreNegocio() << endl;
    inv.guardarEnArchivo(); // Guardar la configuración inicial
}

void gestionarProductos(Inventario& inv) {
    int subOpcion;
    do {
        cout << "\n\tGESTION DE PRODUCTOS" << endl;
        cout << "1. Agregar producto" << endl;
        cout << "2. Eliminar producto por ID" << endl;
        cout << "3. Editar producto por ID" << endl;
        cout << "4. Volver al menu principal" << endl;
        cout << "Elige: ";
        cin >> subOpcion;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (subOpcion) {
            case 1: {
                string nombre;
                double precio;
                int stock;
                cout << "Nombre del producto: ";
                getline(cin, nombre);
                cout << "Precio: $";
                cin >> precio;
                cout << "Stock inicial: ";
                cin >> stock;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                inv.agregarProducto(nombre, precio, stock);
                break;
            }
            case 2: {
                int id;
                cout << "ID del producto a eliminar: ";
                cin >> id;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                inv.eliminarProducto(id);
                break;
            }
            case 3: { //NUEVO: editar
                int id;
                cout << "ID del producto a editar: ";
                cin >> id;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                inv.editarProducto(id);
                break;
            }
            case 4:
                cout << "Volviendo al menu principal..." << endl;
                break;
            default:
                cout << "Opcion no valida." << endl;
        }
    } while (subOpcion != 4);
}

void realizarVenta(Inventario& inv) {
    int id, cantidad;
    cout << "\nREALIZAR VENTA" << endl;
    inv.listarProductos(); // Mostrar productos disponibles
    if (inv.getCantidadProductos() == 0) {
        cout << "No hay productos para vender." << endl;
        return;
    }
    cout << "ID del producto: ";
    cin >> id;
    cout << "Cantidad: ";
    cin >> cantidad;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    inv.realizarVenta(id, cantidad);
}