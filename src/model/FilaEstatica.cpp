// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: <nombre_del_archivo>
// Autores:
//   Samuel Martínez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 202129809 | sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

#include "FilaEstatica.h"

FilaEstatica::FilaEstatica() = default;

FilaEstatica::~FilaEstatica() {
    while (!colaPasajeros.empty()) {
        delete colaPasajeros.front();
        colaPasajeros.pop();
    }
}

bool FilaEstatica::agregarPasajero(Pasajero* p) {
    if (p == nullptr) {
        return false;
    }
    colaPasajeros.push(p);
    return true;
}

Pasajero* FilaEstatica::extraerSiguiente() {
    if (colaPasajeros.empty()) {
        return nullptr;
    }
    Pasajero* p = colaPasajeros.front();
    colaPasajeros.pop();
    return p;
}

bool FilaEstatica::estaVacia() const {
    return colaPasajeros.empty();
}

int FilaEstatica::getCantidadRestante() const {
    return static_cast<int>(colaPasajeros.size());
}