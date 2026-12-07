// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: PasajeroNormal.cpp
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 07/12/2026

#include "PasajeroNormal.h"

PasajeroNormal::PasajeroNormal(Color c) : Pasajero(c) {}

bool PasajeroNormal::puedeAbordar(const Vehiculo& vehiculo) const {
    return !vehiculo.estaLleno() && vehiculo.getColor() == color;
}

std::string PasajeroNormal::getTipo() const {
    return "Normal";
}

int PasajeroNormal::getPuntosAbordaje() const {
    return 10;
}