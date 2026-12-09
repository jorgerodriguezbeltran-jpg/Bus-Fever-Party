// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: <nombre_del_archivo>
// Autores:
//   Samuel Martínez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 202129809 | sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

#include "JuegoModel.h"
#include <fstream>
#include <vector>

JuegoModel::JuegoModel()
    : tablero(nullptr),
      filaEstatica(new FilaEstatica()),
      filaRotatoria(new FilaRotatoria()),
      zonaParqueo(new ZonaParqueo()),
      puntaje(0),
      juegoTerminado(false),
      victoria(false) {}

JuegoModel::~JuegoModel() {
    if (tablero != nullptr) delete tablero;
    delete filaEstatica;
    delete filaRotatoria;
    delete zonaParqueo;
}

Color JuegoModel::stringToColor(const std::string& str) const {
    if (str == "ROJO") return Color::ROJO;
    if (str == "AZUL") return Color::AZUL;
    if (str == "VERDE") return Color::VERDE;
    if (str == "AMARILLO") return Color::AMARILLO;
    if (str == "MORADO") return Color::MORADO;
    return Color::ROJO;
}

void JuegoModel::rellenarFilaRotatoria() {
    while (filaRotatoria->tieneEspacio() && !filaEstatica->estaVacia()) {
        Pasajero* siguiente = filaEstatica->extraerSiguiente();
        if (siguiente != nullptr) {
            filaRotatoria->insertarPasajero(siguiente);
        }
    }
}

bool JuegoModel::moverVehiculoAParqueo(int idVehiculo) {
    if (juegoTerminado || tablero == nullptr) return false;
    if (zonaParqueo->estaLlena()) return false;

    Vehiculo* v = tablero->buscarVehiculoPorId(idVehiculo);
    if (v == nullptr) return false;

    if (!tablero->caminoDespejadoHastaSalida(v)) return false;

    if (zonaParqueo->agregarVehiculo(v)) {
        tablero->removerVehiculo(v);
        ejecutarCicloAbordaje();
        return true;
    }
    return false;
}

void JuegoModel::ejecutarCicloAbordaje() {
    if (juegoTerminado) return;

    rellenarFilaRotatoria();

    bool huboMovimiento = true;
    int rotacionesSinExito = 0;

    while (huboMovimiento && !filaRotatoria->estaVacia() && !zonaParqueo->getVehiculos().empty()) {
        huboMovimiento = false;
        Pasajero* pasajeroActual = filaRotatoria->obtenerEnEmbarque();

        if (pasajeroActual == nullptr) {
            filaRotatoria->rotar();
            huboMovimiento = true;
            continue;
        }

        std::vector<Vehiculo*>& estacionados = zonaParqueo->getVehiculos();
        Vehiculo* vehiculoCompatible = nullptr;

        for (Vehiculo* v : estacionados) {
            if (v != nullptr && pasajeroActual->puedeAbordar(*v)) {
                vehiculoCompatible = v;
                break;
            }
        }

        if (vehiculoCompatible != nullptr) {
            vehiculoCompatible->abordarPasajero();
            Pasajero* abordado = filaRotatoria->removerEnEmbarque();
            delete abordado;

            if (vehiculoCompatible->estaLleno()) {
                puntaje += vehiculoCompatible->calcularBonificacion();
                zonaParqueo->removerVehiculo(vehiculoCompatible);
                delete vehiculoCompatible;
            }

            rellenarFilaRotatoria();
            rotacionesSinExito = 0;
            huboMovimiento = true;
        } else {
            filaRotatoria->rotar();
            rotacionesSinExito++;
            if (rotacionesSinExito < 4) {
                huboMovimiento = true;
            }
        }
    }

    evaluarEstadoPartida();
}

void JuegoModel::evaluarEstadoPartida() {
    if (tablero == nullptr) return;

    bool sinVehiculosEnTablero = tablero->getVehiculos().empty();

    // Si ya salieron todos los vehículos del tablero y se vació la fila estática,
    // realizamos un barrido final de los 4 asientos de la fila rotatoria y declaramos victoria.
    if (sinVehiculosEnTablero && filaEstatica->estaVacia()) {
        for (int i = 0; i < 4; ++i) {
            Pasajero* p = filaRotatoria->obtenerEnEmbarque();
            if (p != nullptr) {
                for (Vehiculo* v : zonaParqueo->getVehiculos()) {
                    if (v != nullptr && p->puedeAbordar(*v)) {
                        v->abordarPasajero();
                        delete filaRotatoria->removerEnEmbarque();
                        if (v->estaLleno()) {
                            puntaje += v->calcularBonificacion();
                            zonaParqueo->removerVehiculo(v);
                            delete v;
                        }
                        break;
                    }
                }
            }
            filaRotatoria->rotar();
        }

        // Liberar cualquier vehículo o pasajero residual en memoria
        while (!zonaParqueo->getVehiculos().empty()) {
            Vehiculo* v = zonaParqueo->getVehiculos().back();
            zonaParqueo->removerVehiculo(v);
            delete v;
        }
        for (int i = 0; i < 4; ++i) {
            Pasajero* p = filaRotatoria->removerEnEmbarque();
            if (p != nullptr) delete p;
            filaRotatoria->rotar();
        }

        juegoTerminado = true;
        victoria = true;
        return;
    }

    // Condición de derrota (bloqueo): zona de parqueo llena (4/4) y ningún pasajero puede abordar
    if (zonaParqueo->estaLlena() && !filaRotatoria->estaVacia()) {
        bool alguienPuedeAbordar = false;
        std::vector<Vehiculo*>& estacionados = zonaParqueo->getVehiculos();

        for (int i = 0; i < 4; ++i) {
            Pasajero* p = filaRotatoria->obtenerEnEmbarque();
            if (p != nullptr) {
                for (Vehiculo* v : estacionados) {
                    if (v != nullptr && p->puedeAbordar(*v)) {
                        alguienPuedeAbordar = true;
                        break;
                    }
                }
            }
            filaRotatoria->rotar();
        }

        if (!alguienPuedeAbordar) {
            juegoTerminado = true;
            victoria = false;
        }
    }
}

bool JuegoModel::cargarNivel(const std::string& filename) {
    std::ifstream file;
    file.open("niveles/" + filename);
    if (!file.is_open()) file.open(filename);
    if (!file.is_open()) file.open("./" + filename);
    if (!file.is_open()) file.open("../niveles/" + filename);
    if (!file.is_open()) return false;

    int filas, cols;
    if (!(file >> filas >> cols)) {
        file.close();
        return false;
    }

    // Reiniciar estructuras de partidas previas
    if (tablero != nullptr) delete tablero;
    delete filaEstatica;
    delete filaRotatoria;
    delete zonaParqueo;

    tablero = new Tablero(filas, cols);
    filaEstatica = new FilaEstatica();
    filaRotatoria = new FilaRotatoria();
    zonaParqueo = new ZonaParqueo();

    int cantVehiculos;
    if (!(file >> cantVehiculos)) {
        file.close();
        return false;
    }

    for (int i = 0; i < cantVehiculos; ++i) {
        int id, x, y;
        std::string tipo, orientacionStr, colorStr;
        if (!(file >> id >> tipo >> x >> y >> orientacionStr >> colorStr)) {
            file.close();
            return false;
        }

        Orientacion o = (orientacionStr == "HORIZONTAL") ? Orientacion::HORIZONTAL : Orientacion::VERTICAL;
        Color c = stringToColor(colorStr);

        if (tipo == "Carro") {
            tablero->agregarVehiculo(new Carro(id, x, y, o, c));
        } else if (tipo == "Bus") {
            int largo, cap;
            if (!(file >> largo >> cap)) {
                file.close();
                return false;
            }
            tablero->agregarVehiculo(new Bus(id, x, y, largo, o, c, cap));
        }
    }

    int cantPasajeros;
    if (!(file >> cantPasajeros)) {
        file.close();
        return false;
    }

    for (int i = 0; i < cantPasajeros; ++i) {
        std::string token1;
        if (!(file >> token1)) {
            file.close();
            return false;
        }

        if (token1 == "VIP") {
            std::string colorStr;
            if (!(file >> colorStr)) {
                file.close();
                return false;
            }
            filaEstatica->agregarPasajero(new PasajeroVIP(stringToColor(colorStr)));
        } else if (token1 == "NORMAL") {
            std::string colorStr;
            if (!(file >> colorStr)) {
                file.close();
                return false;
            }
            filaEstatica->agregarPasajero(new PasajeroNormal(stringToColor(colorStr)));
        } else {
            filaEstatica->agregarPasajero(new PasajeroNormal(stringToColor(token1)));
        }
    }

    file.close();
    puntaje = 0;
    juegoTerminado = false;
    victoria = false;
    rellenarFilaRotatoria();
    return true;
}

Tablero* JuegoModel::getTablero() const { return tablero; }
FilaEstatica* JuegoModel::getFilaEstatica() const { return filaEstatica; }
FilaRotatoria* JuegoModel::getFilaRotatoria() const { return filaRotatoria; }
ZonaParqueo* JuegoModel::getZonaParqueo() const { return zonaParqueo; }
int JuegoModel::getPuntaje() const { return puntaje; }

bool JuegoModel::estaTerminado() const { return juegoTerminado; }
bool JuegoModel::esVictoria() const { return victoria; }
bool JuegoModel::isJuegoTerminado() const { return juegoTerminado; }
bool JuegoModel::isVictoria() const { return victoria; }
