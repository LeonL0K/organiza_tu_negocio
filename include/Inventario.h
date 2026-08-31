#ifndef INVENTARIO_H
#define INVENTARIO_H
#include<vector>
#include<string>
#include"Producto.h"
#include"Venta.h"

class Inventario 
{
    private:
    std::vector<Producto> productos; //Lista dinámica de productos
    std::vector<Venta> historialVentas;
    int siguienteId; //Para asignar IDs automáticos
    std::string nombreNegocio; //Nombre del negocio (configuración)
    static constexpr int STOCK_MINIMO=6; //unmbral para considerar bajo stock

    public:
    //Constructor
    Inventario();
    void ordenarProductosPorNombre();
    void ordenarProductosPorPrecio();
    void agregarVentaAlHistorial(const Venta& venta);
    void guardarHistorialEnArchivo() const;
    void cargarHistorialDesdeArchivo();
    void mostrarHistorialVentas() const;

    //Getters y Setters, básicos por el momento
    void setNombreNegocio(const std::string& nombre);
    std::string getNombreNegocio() const;

    //Métodos de gestión de productos
    void agregarProducto(const std::string& nombre, double precio, int stock);
    bool eliminarProducto(int id);
    void editarProducto(int id);
    Producto* buscarProductoPorId(int id); //Devuelve puntero, y si no existe devuelve nulltpr
    void buscarProductoPorNombre(const std::string& nombre) const; //Muestra resultado
    void listarProductos() const;
    void mostrarProductosConStockBajo() const;  // Muestra alertas de stock bajo

    //Método para vender (restar stock)
    bool realizarVenta(int id, int cantidad);

    //Persistencia (guardar y cargar)
    void guardarEnArchivo() const;
    void cargarDesdeArchivo();
    
    //Método para obtener la cantidad de productos
    int getCantidadProductos() const;
};
#endif