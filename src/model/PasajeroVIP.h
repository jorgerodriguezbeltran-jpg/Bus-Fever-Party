// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: PasajeroVIP.h
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 07/12/2026

/*
  ==============================================================================
  TARJETA CRC - Clase: PasajeroVIP
  ==============================================================================
  Responsabilidades:
  - Representar un pasajero con pase VIP (comodín de color).
  - Permitir el abordaje en cualquier vehículo estacionado que tenga cupo libre.

  Colaboradores:
  - Pasajero (Clase padre)
  - Vehiculo
  ==============================================================================
*/

#ifndef PASAJEROVIP_H
#define PASAJEROVIP_H

#include "Pasajero.h"

/**
 * @class PasajeroVIP
 * @brief Pasajero especial que puede abordar cualquier vehículo con cupo disponible.
 */
class PasajeroVIP : public Pasajero {
public:
    explicit PasajeroVIP(Color c);

    bool puedeAbordar(const Vehiculo& vehiculo) const override;
    std::string getTipo() const override;
    int getPuntosAbordaje() const override;
};

#endif