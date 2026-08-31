#include "Venta.h"

Venta::Venta(const std::string& fecha, const std::string& producto, int cant, double tot)
    : fechaHora(fecha), nombreProducto(producto), cantidad(cant), total(tot) {}

std::string Venta::getFechaHora() const { return fechaHora; }
std::string Venta::getNombreProducto() const { return nombreProducto; }
int Venta::getCantidad() const { return cantidad; }
double Venta::getTotal() const { return total; }