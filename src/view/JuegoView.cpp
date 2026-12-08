// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: JuegoView.cpp
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

#include "JuegoView.h"
#include <iostream>
#include <iomanip>
#include <vector>

std::string JuegoView::colorToString(Color c) const {
    switch (c) {
        case Color::ROJO: return "ROJO";
        case Color::AZUL: return "AZUL";
        case Color::VERDE: return "VERDE";
        case Color::MORADO: return "MORADO";
        case Color::AMARILLO: return "AMARILLO";
        default: return "DESCONOCIDO";
    }
}

std::string JuegoView::orientacionToString(Orientacion o) const {
    return (o == Orientacion::HORIZONTAL) ? "HORIZONTAL" : "VERTICAL";
}

void JuegoView::mostrarMenuPrincipal() const {
    std::cout << "\n========================================\n";
    std::cout << "     BUS FEVER PARTY! - MENU PRINCIPAL  \n";
    std::cout << "========================================\n";
    std::cout << "1. Cargar y Jugar Nivel (.txt)\n";
    std::cout << "2. Salir\n";
    std::cout << "Seleccione una opcion: ";
}

void JuegoView::mostrarTablero(JuegoModel* model) const {
    if (!model || !model->getTablero()) return;

    Tablero* tablero = model->getTablero();
    int filas = tablero->getFilas();
    int cols = tablero->getColumnas();
    const auto& vehiculos = tablero->getVehiculos();

    std::cout << "\n======================================================\n";
    std::cout << "       ESTADO ACTUAL DEL TABLERO  |  PUNTAJE: " << model->getPuntaje() << "\n";
    std::cout << "======================================================\n";

    // Construir matriz visual de celdas ocupadas por ID
    std::vector<std::vector<int>> grid(filas, std::vector<int>(cols, 0));
    for (const Vehiculo* v : vehiculos) {
        if (!v) continue;
        int x = v->getPosX();
        int y = v->getPosY();
        int largo = v->getLargo();
        for (int k = 0; k < largo; ++k) {
            if (v->getOrientacion() == Orientacion::HORIZONTAL && y + k < cols) {
                grid[x][y + k] = v->getId();
            } else if (v->getOrientacion() == Orientacion::VERTICAL && x + k < filas) {
                grid[x + k][y] = v->getId();
            }
        }
    }

    // Imprimir cuadrícula
    std::cout << "    ";
    for (int c = 0; c < cols; ++c) std::cout << std::setw(3) << c;
    std::cout << "\n   +" << std::string(cols * 3 + 1, '-') << "+\n";
    for (int f = 0; f < filas; ++f) {
        std::cout << std::setw(2) << f << " |";
        for (int c = 0; c < cols; ++c) {
            if (grid[f][c] == 0) std::cout << "  .";
            else std::cout << std::setw(3) << grid[f][c];
        }
        std::cout << " |\n";
    }
    std::cout << "   +" << std::string(cols * 3 + 1, '-') << "+\n\n";

    // Listado detallado con tipo polimórfico (Carro vs Bus)
    std::cout << "Vehiculos activos en cuadricula (" << vehiculos.size() << "):\n";
    if (vehiculos.empty()) {
        std::cout << "  [!] No quedan vehiculos en la cuadricula.\n";
    } else {
        for (const Vehiculo* v : vehiculos) {
            if (v) {
                bool libre = tablero->caminoDespejadoHastaSalida(const_cast<Vehiculo*>(v));
                std::cout << "  -> ID: " << v->getId()
                          << " [" << v->getType() << "]"
                          << " | Color: " << colorToString(v->getColor())
                          << " | Cupo: " << v->getCapacidadMaxima()
                          << " | Pos: (" << v->getX() << "," << v->getY() << ")"
                          << " | Ori: " << orientacionToString(v->getOrientacion())
                          << (libre ? " [SALIDA LIBRE]" : " [BLOQUEADO]")
                          << "\n";
            }
        }
    }
}

void JuegoView::mostrarEstadoParqueoYFilas(JuegoModel* model) const {
    if (!model) return;

    std::cout << "\n---------------- ZONA DE PARQUEO ---------------------\n";
    if (model->getZonaParqueo()) {
        const auto& parqueo = model->getZonaParqueo()->getVehiculos();
        std::cout << "Espacios ocupados: " << parqueo.size() << "/4\n";
        for (const Vehiculo* v : parqueo) {
            if (v) {
                std::cout << "  [Parqueado] ID: " << v->getId()
                          << " [" << v->getType() << "]"
                          << " | Color: " << colorToString(v->getColor())
                          << " | Pasajeros: " << v->getPasajerosAbordo()
                          << "/" << v->getCapacidad() << "\n";
            }
        }
    }

    std::cout << "\n---------------- FILAS DE PASAJEROS ------------------\n";
    if (model->getFilaRotatoria()) {
        Pasajero* enEmbarque = model->getFilaRotatoria()->obtenerEnEmbarque();
        std::cout << "Turno de embarque (Fila Rotatoria): ";
        if (enEmbarque != nullptr) {
            std::cout << "[" << enEmbarque->getTipo() << " - "
                      << colorToString(enEmbarque->getColor()) << "]\n";
        } else {
            std::cout << "[VACIO]\n";
        }
    }

    if (model->getFilaEstatica()) {
        std::cout << "Pasajeros esperando en Fila Estatica: "
                  << model->getFilaEstatica()->getCantidadRestante() << "\n";
    }
    std::cout << "======================================================\n";
}

void JuegoView::mostrarMensaje(const std::string& msg) const {
    std::cout << "\n[Info] " << msg << std::endl;
}