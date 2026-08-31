#ifndef VENTA_H
#define VENTA_H

#include <string>
#include <ctime>

class Venta {
private:
    std::string fechaHora;
    std::string nombreProducto;
    int cantidad;
    double total;

public:
    // Constructor
    Venta(const std::string& fecha, const std::string& producto, int cant, double tot);

    // Getters
    std::string getFechaHora() const;
    std::string getNombreProducto() const;
    int getCantidad() const;
    double getTotal() const;
};

#endif