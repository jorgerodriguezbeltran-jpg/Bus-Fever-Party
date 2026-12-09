// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: <nombre_del_archivo>
// Autores:
//   Samuel Martínez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 202129809 | sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

#include "ZonaParqueo.h"
#include <algorithm>

ZonaParqueo::ZonaParqueo(int cap) : maxCapacidad(cap > 0 ? cap : 4) {}

ZonaParqueo::~ZonaParqueo() {
    for (Vehiculo* v : espacios) {
        delete v;
    }
    espacios.clear();
}

bool ZonaParqueo::agregarVehiculo(Vehiculo* v) {
    if (v == nullptr || estaLlena()) {
        return false;
    }
    // Evitar duplicar el mismo puntero en la zona de parqueo
    if (std::find(espacios.begin(), espacios.end(), v) != espacios.end()) {
        return false;
    }
    espacios.push_back(v);
    return true;
}

void ZonaParqueo::removerVehiculo(Vehiculo* v) {
    espacios.erase(std::remove(espacios.begin(), espacios.end(), v), espacios.end());
}

bool ZonaParqueo::estaLlena() const {
    return espacios.size() >= static_cast<size_t>(maxCapacidad);
}

bool ZonaParqueo::estaVacia() const {
    return espacios.empty();
}

int ZonaParqueo::getCuposDisponibles() const {
    int disponibles = maxCapacidad - static_cast<int>(espacios.size());
    return disponibles > 0 ? disponibles : 0;
}

int ZonaParqueo::getMaxCapacidad() const {
    return maxCapacidad;
}

std::vector<Vehiculo*>& ZonaParqueo::getVehiculos() {
    return espacios;
}

const std::vector<Vehiculo*>& ZonaParqueo::getVehiculos() const {
    return espacios;
}