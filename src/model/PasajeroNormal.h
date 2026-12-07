// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: PasajeroNormal.h
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 07/12/2026

/*
  ==============================================================================
  TARJETA CRC - Clase: PasajeroNormal
  ==============================================================================
  Responsabilidades:
  - Representar un pasajero estándar que exige coincidencia exacta de color.
  - Implementar la regla de abordaje estricto por color.

  Colaboradores:
  - Pasajero (Clase padre)
  - Vehiculo
  ==============================================================================
*/

#ifndef PASAJERONORMAL_H
#define PASAJERONORMAL_H

#include "Pasajero.h"

/**
 * @class PasajeroNormal
 * @brief Pasajero estándar que solo aborda vehículos de su mismo color.
 */
class PasajeroNormal : public Pasajero {
public:
    explicit PasajeroNormal(Color c);

    bool puedeAbordar(const Vehiculo& vehiculo) const override;
    std::string getTipo() const override;
    int getPuntosAbordaje() const override;
};

#endif