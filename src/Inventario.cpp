#include "Inventario.h"
#include "Colores.h"
#include<iostream>
#include<fstream> //Para manejo de archivos
#include<iomanip> //Para dar formato a la salida en tablas
#include<limits>
#include<algorithm>

//Constructor: inicializa el ID y carga los datos automáticamente
Inventario::Inventario() : siguienteId(1){
    cargarDesdeArchivo(); //Al iniciar carga los datos guardados
}

//Configuración del negocio
void Inventario::setNombreNegocio(const std::string& nombre){
    nombreNegocio=nombre;
}

std::string Inventario::getNombreNegocio() const{
    return nombreNegocio;
}

//Gestión de productos
void Inventario::agregarProducto(const std::string& nombre, double precio, int stock)
{
    //Crear un nuevo producto con el id actual y luego incrementarlo
    Producto nuevoProducto(siguienteId, nombre, precio, stock);
    productos.push_back(nuevoProducto);
    siguienteId++;
    std::cout << VERDE << "Producto agregado con ID " << nuevoProducto.getId() << RESET << std::endl;
}

bool Inventario::eliminarProducto(int id) {
    for (auto it = productos.begin(); it != productos.end(); ++it) {
        if (it->getId() == id) {
            productos.erase(it);
            std::cout << VERDE << "Producto eliminado correctamente." << RESET << std::endl;
            return true;
        }
    }
    std::cout << ROJO << "No se encontro un producto con el ID " << id << RESET << std::endl;
    return false;
}

Producto* Inventario::buscarProductoPorId(int id) 
{
    for (auto &producto : productos) {
        if (producto.getId() == id) {
            return &producto;  // Devuelve la dirección de memoria del producto
        }
    }
    return nullptr;  // Significa que no se encontró
}

void Inventario::buscarProductoPorNombre(const std::string& nombre) const 
{
    bool encontrado = false;
    std::cout << "\n--- Resultados de busqueda para '" << nombre << "' ---" << std::endl;
    for (const auto& producto : productos) {
        // Buscar coincidencia parcial (sin distinguir mayúsculas/minúsculas)
        std::string nombreProducto = producto.getNombre();
        if (nombreProducto.find(nombre) != std::string::npos) {
            std::cout << "ID: " << producto.getId() 
                      << " | Nombre: " << producto.getNombre()
                      << " | Precio: $" << std::fixed << std::setprecision(2) << producto.getPrecio()
                      << " | Stock: " << producto.getStock() << std::endl;
            encontrado = true;
        }
    }
    if (!encontrado) {
        std::cout << "No se encontraron productos con ese nombre." << std::endl;
    }
}

void Inventario::listarProductos() const {
    if (productos.empty()) {
        std::cout << "El inventario esta vacio." << std::endl;
        return;
    }
    std::cout << "\n--- LISTA DE PRODUCTOS ---" << std::endl;
    std::cout << std::left << std::setw(6) << "ID" 
              << std::setw(25) << "Nombre"
              << std::setw(12) << "Precio"
              << std::setw(10) << "Stock" << std::endl;
    std::cout << "-----------------------------------------------------------" << std::endl;
    for (const auto& producto : productos) {
        std::cout << std::left << std::setw(6) << producto.getId()
                  << std::setw(25) << producto.getNombre()
                  << "$" << std::setw(11) << std::fixed << std::setprecision(2) << producto.getPrecio()
                  << std::setw(10) << producto.getStock() << std::endl;
    }
     std::cout << "----------------------------------------" << std::endl;
    
    // Aquí llamamos a la función de alertas
    mostrarProductosConStockBajo();
}

//Ventas (restar stock)
bool Inventario::realizarVenta(int id, int cantidad) {
    Producto* producto = buscarProductoPorId(id);
    if (producto == nullptr) {
        std::cout << ROJO << "Producto no encontrado." << RESET << std::endl;
        return false;
    }
    if (producto->restarStock(cantidad)) {
        std::cout << VERDE << "Venta realizada. Total: $" 
                  << std::fixed << std::setprecision(2) << producto->getPrecio() * cantidad << RESET << std::endl;
        return true;
    } else {
        std::cout << ROJO << "Stock insuficiente. Disponible: " << producto->getStock() << RESET << std::endl;
        return false;
    }
}

//Persistencia en Archivos
void Inventario::guardarEnArchivo() const {
    std::ofstream archivo("data/inventario.txt");
    if (!archivo) {
        std::cout << ROJO << "Error al abrir el archivo para guardar." << RESET << std::endl;
        return;
    }
    // Guardar el nombre del negocio y el siguiente ID
    archivo << nombreNegocio << std::endl;
    archivo << siguienteId << std::endl;

    // Guardar cada producto
    for (const auto& producto : productos) {
        archivo << producto.getId() << "|"
                << producto.getNombre() << "|"
                << producto.getPrecio() << "|"
                << producto.getStock() << std::endl;
    }
    archivo.close();
    std::cout << "Datos guardados correctamente." << std::endl;
}

void Inventario::cargarDesdeArchivo() {
    std::ifstream archivo("data/inventario.txt");
    if (!archivo) {
        // No existe el archivo, es la primera ejecución
        std::cout << AMARILLO << "No se encontraron datos previos. Iniciando inventario nuevo." << RESET<< std::endl;
        return;
    }

    // Leer el nombre del negocio
    std::getline(archivo, nombreNegocio);
    
    // Leer el siguiente ID
    archivo >> siguienteId;
    archivo.ignore(); // Ignorar el salto de línea

    // Leer productos (formato: ID|Nombre|Precio|Stock)
    int id, stock;
    double precio;
    std::string nombre;
    char separador; // Para leer el '|'

    while (archivo >> id >> separador) {
        std::getline(archivo, nombre, '|');
        archivo >> precio >> separador >> stock;
        archivo.ignore(); // Ignorar el salto de línea

        Producto producto(id, nombre, precio, stock);
        productos.push_back(producto);
    }
    archivo.close();
    std::cout << VERDE << "Datos cargados correctamente. (" << productos.size() << " productos)" << RESET << std::endl;
}

void Inventario::editarProducto(int id) {
    Producto* producto = buscarProductoPorId(id);
    if (producto == nullptr) {
        std::cout << ROJO << "No se encontró un producto con ID " << id << RESET <<   std::endl;
        return;
    }

    std::cout << AMARILLO << "\n--- Editando producto: " << producto->getNombre() << " (ID: " << id << ") ---" << RESET << std::endl;
    
    std::string nuevoNombre;
    double nuevoPrecio;
    int nuevoStock;

    // 1. Editar nombre
    std::cout << "Nuevo nombre (actual: " << producto->getNombre() << "): ";
    std::getline(std::cin, nuevoNombre);
    if (!nuevoNombre.empty()) {
        producto->setNombre(nuevoNombre);
    }

    // 2. Editar precio
    std::cout << "Nuevo precio (actual: $" << producto->getPrecio() << "): ";
    std::cin >> nuevoPrecio;
    if (nuevoPrecio >= 0) {
        producto->setPrecio(nuevoPrecio);
    } else {
        std::cout << "Precio no válido, manteniendo el actual." << std::endl;
    }

    // 3. Editar stock
    std::cout << "Nuevo stock (actual: " << producto->getStock() << "): ";
    std::cin >> nuevoStock;
    if (nuevoStock >= 0) {
        producto->setStock(nuevoStock);
    } else {
        std::cout << "Stock no valido, manteniendo el actual." << std::endl;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Producto actualizado correctamente." << std::endl;
}

void Inventario::mostrarProductosConStockBajo() const {
    bool hayStockBajo = false;
    std::cout << "\n--- ALERTAS DE STOCK BAJO ---" << std::endl;
    
    for (const auto& producto : productos) {
        // Caso 1: Stock bajo pero mayor que 0
        if (producto.getStock() < STOCK_MINIMO && producto.getStock() > 0) {
            std::cout << AMARILLO << "Producto: " << producto.getNombre()
                      << " (ID: " << producto.getId() << ")"
                      << " - Stock actual: " << producto.getStock() 
                      << " (Mínimo recomendado: " << STOCK_MINIMO << ")" << RESET << std::endl;
            hayStockBajo = true;
        } 
        // Caso 2: Stock agotado (0)
        else if (producto.getStock() == 0) {
            std::cout << ROJO << "AGOTADO: " << producto.getNombre()
                      << " (ID: " << producto.getId() << ")" << ROJO << std::endl;
            hayStockBajo = true;
        }
    }
    
    if (!hayStockBajo) {
        std::cout << "Todos los productos tienen stock suficiente." << std::endl;
    }
}

void Inventario::ordenarProductosPorNombre() {
    if (productos.size() <= 1) {
        std::cout << AMARILLO << "No hay suficientes productos para ordenar (necesitas al menos 2)." << RESET << std::endl;
        return;
    }

    std::sort(productos.begin(), productos.end(), [](const Producto& a, const Producto& b) {
        return a.getNombre() < b.getNombre();  // Orden alfabético A-Z
    });

    std::cout << VERDE << "Productos ordenados alfabéticamente (A-Z)." << RESET << std::endl;
}

void Inventario::ordenarProductosPorPrecio() {
    if (productos.size() <= 1) {
        std::cout << AMARILLO << "No hay suficientes productos para ordenar (necesitas al menos 2)." << RESET << std::endl;
        return;
    }

    std::sort(productos.begin(), productos.end(), [](const Producto& a, const Producto& b) {
        return a.getPrecio() < b.getPrecio();  // Orden de menor a mayor precio
    });

    std::cout << VERDE << "Productos ordenados por precio (menor a mayor)." << RESET << std::endl;
}

// --- Métodos auxiliares ---
int Inventario::getCantidadProductos() const {
    return productos.size();
}
