// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: Pasajero.h
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 07/12/2026

/*
  ==============================================================================
  TARJETA CRC - Clase: Pasajero (Abstracta)
  ==============================================================================
  Responsabilidades:
  - Definir la interfaz base polimórfica para todos los tipos de pasajeros.
  - Almacenar y retornar el color asociado al pasajero.
  - Delegar a las subclases la regla de validación de abordaje sobre un Vehiculo.

  Colaboradores:
  - Enums (Color)
  - Vehiculo
  ==============================================================================
*/

#ifndef PASAJERO_H
#define PASAJERO_H

#include <string>
#include "Enums.h"
#include "Vehiculo.h"

/**
 * @class Pasajero
 * @brief Clase abstracta base que representa a un pasajero en la fila de espera.
 */
class Pasajero {
protected:
    Color color;

public:
    /**
     * @brief Constructor base de Pasajero.
     * @param c Color asignado al pasajero.
     */
    explicit Pasajero(Color c);

    /**
     * @brief Destructor virtual por defecto.
     */
    virtual ~Pasajero() = default;

    /**
     * @brief Obtiene el color del pasajero.
     * @return Color del pasajero.
     */
    Color getColor() const;

    /**
     * @brief Evalúa polimórficamente si el pasajero puede abordar un vehículo dado.
     * @param vehiculo Referencia al vehículo estacionado candidato.
     * @return true si cumple la regla de abordaje y hay cupo disponible.
     */
    virtual bool puedeAbordar(const Vehiculo& vehiculo) const = 0;

    /**
     * @brief Retorna la categoría del pasajero ("Normal" o "VIP").
     */
    virtual std::string getTipo() const = 0;

    /**
     * @brief Retorna los puntos base otorgados al abordar.
     */
    virtual int getPuntosAbordaje() const = 0;
};

#endif