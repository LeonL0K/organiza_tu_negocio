#include "Producto.h"
#include<iostream>

//Constructor
Producto::Producto(int _id, const std::string& _nombre, double _precio, int _stock)
{
    id=_id;
    nombre=_nombre;
    precio=_precio;
    stock=_stock;
}

//Getters, solo devuelven los valores
int Producto::getId() const{
    return id;
}

std::string Producto::getNombre() const{
    return nombre;
}

double Producto::getPrecio() const{
    return precio;
}

int Producto::getStock() const{
    return stock;
}

//Setters, permiten modificar los valores
void Producto::setNombre(const std::string& _nombre){
    nombre=_nombre;
}

void Producto::setPrecio(double _precio){
    //Así evitamos que el precio sea negativo
    if(_precio>=0)
    {
        precio=_precio;
    } else{
        precio=0;
    }
}

void Producto::setStock(int _stock){
    //Para evitar que el stock sea negativo
    if(_stock>=0){
        stock=_stock;
    } else{
        stock=0;
    }
}

//Método para retar stock en la venta
bool Producto::restarStock(int cantidad){
    //verifica si hay suficiente stock
    if(cantidad>0 && stock>=cantidad){
        stock-=cantidad;
        return true; //venta exitosa
    } else{
        return false; //no hay suficiente stock o cantidad inválida
    }
}