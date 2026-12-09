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