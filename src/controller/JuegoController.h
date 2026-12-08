// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: JuegoController.h
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

/*
  ==============================================================================
  TARJETA CRC - Clase: JuegoController
  ==============================================================================
  Responsabilidades:
  - Actuar como intermediario entre la entrada del jugador (Vista) y el Modelo.
  - Validar la existencia del vehículo seleccionado y delegar su movimiento al
    modelo, notificando el resultado en la vista.

  Colaboradores:
  - JuegoModel, JuegoView, Vehiculo
  ==============================================================================
*/

#ifndef JUEGOCONTROLLER_H
#define JUEGOCONTROLLER_H

#include "JuegoModel.h"
#include "JuegoView.h"

/**
 * @class JuegoController
 * @brief Módulo controlador que coordina eventos de entrada entre Vista y Modelo.
 */
class JuegoController {
private:
    JuegoModel* model;
    JuegoView* view;

public:
    /**
     * @brief Constructor del controlador MVC.
     * @param m Puntero al modelo del juego.
     * @param v Puntero a la vista en consola.
     */
    JuegoController(JuegoModel* m, JuegoView* v);

    /**
     * @brief Inicia la presentación del menú principal.
     */
    void iniciarJuego();

    /**
     * @brief Procesa el intento de mover un vehículo hacia la zona de parqueo.
     * @param id Identificador único del vehículo seleccionado por el usuario.
     */
    void seleccionarYMoverVehiculo(int id);
};

#endif