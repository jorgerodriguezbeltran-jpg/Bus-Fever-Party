// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: PasajeroVIP.cpp
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 07/12/2026

#include "PasajeroVIP.h"

PasajeroVIP::PasajeroVIP(Color c) : Pasajero(c) {}

bool PasajeroVIP::puedeAbordar(const Vehiculo& vehiculo) const {
    return !vehiculo.estaLleno();
}

std::string PasajeroVIP::getTipo() const {
    return "VIP";
}

int PasajeroVIP::getPuntosAbordaje() const {
    return 25;
}