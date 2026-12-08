// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: JuegoView.h
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

/*
  ==============================================================================
  TARJETA CRC - Clase: JuegoView
  ==============================================================================
  Responsabilidades:
  - Gestionar la presentación visual en consola (Vista del patrón MVC).
  - Renderizar la cuadrícula del tablero, la zona de parqueo, la fila estática,
    la fila rotatoria y el puntaje acumulado.
  - Mostrar los tipos polimórficos de vehículos (Carro/Bus) y pasajeros
    (Normal/VIP).

  Colaboradores:
  - JuegoModel, Tablero, ZonaParqueo, FilaEstatica, FilaRotatoria, Vehiculo, Pasajero
  ==============================================================================
*/

#ifndef JUEGOVIEW_H
#define JUEGOVIEW_H

#include <string>
#include "Enums.h"
#include "JuegoModel.h"

/**
 * @class JuegoView
 * @brief Gestiona la interfaz gráfica en modo texto y presentación en consola.
 */
class JuegoView {
private:
    std::string colorToString(Color c) const;
    std::string orientacionToString(Orientacion o) const;

public:
    /**
     * @brief Muestra el menú principal del juego en consola.
     */
    void mostrarMenuPrincipal() const;

    /**
     * @brief Renderiza la cuadrícula (grid) y el listado detallado de vehículos activos.
     * @param model Puntero al modelo del juego.
     */
    void mostrarTablero(JuegoModel* model) const;

    /**
     * @brief Muestra el estado de la zona de parqueo, fila rotatoria, fila estática y puntaje.
     * @param model Puntero al modelo del juego.
     */
    void mostrarEstadoParqueoYFilas(JuegoModel* model) const;

    /**
     * @brief Imprime mensajes informativos o alertas de movimiento en consola.
     * @param msg Texto del mensaje a desplegar.
     */
    void mostrarMensaje(const std::string& msg) const;
};

#endif