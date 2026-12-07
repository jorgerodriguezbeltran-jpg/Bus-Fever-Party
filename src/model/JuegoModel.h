// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: JuegoModel.h
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 02/11/2026

/*
  ==============================================================================
  TARJETA CRC - Clase: JuegoModel
  ==============================================================================
  Responsabilidades:
  - Cargar el estado inicial de la partida desde archivos planos (.txt).
  - Coordinar la interacción entre el Tablero, Filas y ZonaParqueo.
  - Ejecutar el ciclo de abordaje polimórfico, rotación y verificación de
    victoria o derrota.

  Colaboradores:
  - Tablero, FilaEstatica, FilaRotatoria, ZonaParqueo, Carro, Bus,
    Pasajero, PasajeroNormal, PasajeroVIP
  ==============================================================================
*/

#ifndef JUEGOMODEL_H
#define JUEGOMODEL_H

#include <string>
#include "Enums.h"
#include "Tablero.h"
#include "Carro.h"
#include "Bus.h"
#include "Pasajero.h"
#include "PasajeroNormal.h"
#include "PasajeroVIP.h"
#include "FilaEstatica.h"
#include "FilaRotatoria.h"
#include "ZonaParqueo.h"

/**
 * @class JuegoModel
 * @brief Administrador central del estado del juego, reglas y carga de niveles.
 */
class JuegoModel {
private:
    Tablero* tablero;
    FilaEstatica* filaEstatica;
    FilaRotatoria* filaRotatoria;
    ZonaParqueo* zonaParqueo;
    int puntaje;
    bool juegoTerminado;
    bool victoria;

    Color stringToColor(const std::string& str) const;
    void rellenarFilaRotatoria();
    void evaluarEstadoPartida();

public:
    JuegoModel();
    ~JuegoModel();

    bool moverVehiculoAParqueo(int idVehiculo);
    void ejecutarCicloAbordaje();
    bool cargarNivel(const std::string& filename);

    Tablero* getTablero() const;
    FilaEstatica* getFilaEstatica() const;
    FilaRotatoria* getFilaRotatoria() const;
    ZonaParqueo* getZonaParqueo() const;
    int getPuntaje() const;

    bool estaTerminado() const;
    bool esVictoria() const;
    bool isJuegoTerminado() const;
    bool isVictoria() const;
};

#endif