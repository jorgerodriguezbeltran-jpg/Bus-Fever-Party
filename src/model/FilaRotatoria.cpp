// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: <nombre_del_archivo>
// Autores:
//   Samuel Martínez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 202129809 | sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

#include "FilaRotatoria.h"

FilaRotatoria::FilaRotatoria(int cap)
    : capacidad(cap > 0 ? cap : 4), posicionEmbarque(0), asientos(cap > 0 ? cap : 4, nullptr) {}

FilaRotatoria::~FilaRotatoria() {
    for (Pasajero*& p : asientos) {
        if (p != nullptr) {
            delete p;
            p = nullptr;
        }
    }
}

bool FilaRotatoria::agregarPasajero(Pasajero* p) {
    return insertarPasajero(p);
}

Pasajero* FilaRotatoria::extraerSiguiente() {
    return removerEnEmbarque();
}

bool FilaRotatoria::insertarPasajero(Pasajero* p) {
    if (p == nullptr) {
        return false;
    }
    for (int i = 0; i < capacidad; ++i) {
        if (asientos[i] == nullptr) {
            asientos[i] = p;
            return true;
        }
    }
    return false;
}

Pasajero* FilaRotatoria::obtenerEnEmbarque() const {
    if (capacidad <= 0) {
        return nullptr;
    }
    return asientos[posicionEmbarque];
}

Pasajero* FilaRotatoria::removerEnEmbarque() {
    if (capacidad <= 0) {
        return nullptr;
    }
    Pasajero* p = asientos[posicionEmbarque];
    asientos[posicionEmbarque] = nullptr;
    return p;
}

void FilaRotatoria::rotar() {
    if (capacidad > 0) {
        posicionEmbarque = (posicionEmbarque + 1) % capacidad;
    }
}

bool FilaRotatoria::estaVacia() const {
    for (const auto& p : asientos) {
        if (p != nullptr) {
            return false;
        }
    }
    return true;
}

bool FilaRotatoria::tieneEspacio() const {
    for (const auto& p : asientos) {
        if (p == nullptr) {
            return true;
        }
    }
    return false;
}

int FilaRotatoria::getCapacidad() const {
    return capacidad;
}

int FilaRotatoria::getPosicionEmbarque() const {
    return posicionEmbarque;
}

const std::vector<Pasajero*>& FilaRotatoria::getAsientos() const {
    return asientos;
}