// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: Tablero.cpp
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 02/11/2026

#include "Tablero.h"

Tablero::Tablero(int f, int c) : filas(f), columnas(c) {}

Tablero::~Tablero() {
    for (Vehiculo* v : vehiculos) {
        delete v;
    }
    vehiculos.clear();
}

int Tablero::getFilas() const {
    return filas;
}

int Tablero::getColumnas() const {
    return columnas;
}

const std::vector<Vehiculo*>& Tablero::getVehiculos() const {
    return vehiculos;
}

void Tablero::agregarVehiculo(Vehiculo* v) {
    if (v != nullptr) {
        vehiculos.push_back(v);
    }
}

Vehiculo* Tablero::buscarVehiculoPorId(int id) {
    for (Vehiculo* v : vehiculos) {
        if (v->getId() == id) {
            return v;
        }
    }
    return nullptr;
}

bool Tablero::hayVehiculoEn(int f, int c, Vehiculo* ignorar) const {
    for (Vehiculo* v : vehiculos) {
        if (v == ignorar) continue;

        int vx = v->getPosX();
        int vy = v->getPosY();
        int vlargo = v->getLargo();
        Orientacion ori = v->getOrientacion();

        if (ori == Orientacion::HORIZONTAL) {
            if (vx == f && c >= vy && c < vy + vlargo) return true;
        } else {
            if (vy == c && f >= vx && f < vx + vlargo) return true;
        }
    }
    return false;
}

bool Tablero::caminoDespejadoHastaSalida(Vehiculo* v) const {
    if (!v) return false;

    int x = v->getPosX();
    int y = v->getPosY();
    int largo = v->getLargo();
    Orientacion ori = v->getOrientacion();

    if (ori == Orientacion::HORIZONTAL) {
        for (int col = y + largo; col < columnas; ++col) {
            if (hayVehiculoEn(x, col, v)) return false;
        }
    } else {
        for (int fila = x + largo; fila < filas; ++fila) {
            if (hayVehiculoEn(fila, y, v)) return false;
        }
    }
    return true;
}

bool Tablero::removerVehiculo(Vehiculo* v) {
    for (auto it = vehiculos.begin(); it != vehiculos.end(); ++it) {
        if (*it == v) {
            vehiculos.erase(it);
            return true;
        }
    }
    return false;
}