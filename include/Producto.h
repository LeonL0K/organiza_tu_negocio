#ifndef PRODUCTO_H
#define PRODUCTO_H
#include<string>

class Producto 
{
    private: //Atributos o datos privados
    int id;
    std::string nombre;
    double precio;
    int stock;

    public: //Constructor, lo llamamos para crear un nuevo producto
    Producto(int _id, const std::string& _nombre, double _precio, int _stock);
    
    //Getters para obtener los datos
    int getId() const;
    std::string getNombre() const;
    double getPrecio() const;
    int getStock() const;

    //Setters para modificar los datos
    void setNombre(const std::string& _nombre);
    void setPrecio(double _precio);
    void setStock(int _stock);

    //Método para reducir el stock al vender
    bool restarStock(int cantidad);
};
#endif