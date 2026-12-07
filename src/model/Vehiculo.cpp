// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: Vehiculo.cpp
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 07/12/2026

#include "Vehiculo.h"

Vehiculo::Vehiculo(int idVal, int x, int y, int l, Orientacion o, Color c, int cap)
    : id(idVal), posX(x), posY(y), largo(l), orientacion(o), color(c),
      capacidadMaxima(cap), pasajerosActuales(0) {}

bool Vehiculo::abordarPasajero() {
    if (!estaLleno()) {
        pasajerosActuales++;
        return true;
    }
    return false;
}

bool Vehiculo::estaLleno() const {
    return pasajerosActuales >= capacidadMaxima;
}

int Vehiculo::getId() const { return id; }
Color Vehiculo::getColor() const { return color; }
int Vehiculo::getPosX() const { return posX; }
int Vehiculo::getPosY() const { return posY; }
int Vehiculo::getLargo() const { return largo; }
Orientacion Vehiculo::getOrientacion() const { return orientacion; }
int Vehiculo::getPasajerosActuales() const { return pasajerosActuales; }
int Vehiculo::getCapacidadMaxima() const { return capacidadMaxima; }

int Vehiculo::getX() const { return posX; }
int Vehiculo::getY() const { return posY; }
int Vehiculo::getCapacidad() const { return capacidadMaxima; }
int Vehiculo::getPasajerosAbordo() const { return pasajerosActuales; }

void Vehiculo::setPosX(int x) { posX = x; }
void Vehiculo::setPosY(int y) { posY = y; }