// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: <nombre_del_archivo>
// Autores:
//   Samuel Martínez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 202129809 | sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

/*
  ==============================================================================
  TARJETA CRC - Clase: Fila (Abstracta)
  ==============================================================================
  Responsabilidades:
  - Definir la interfaz polimórfica común para las estructuras de espera de
    pasajeros en el sistema (agregar, extraer y consultar estado).

  Colaboradores:
  - Pasajero
  ==============================================================================
*/

#ifndef FILA_H
#define FILA_H

#include "Pasajero.h"

/**
 * @class Fila
 * @brief Clase base abstracta que define el contrato polimórfico de una fila de pasajeros.
 */
class Fila {
public:
    /**
     * @brief Destructor virtual por defecto para garantizar la correcta liberación polimórfica.
     */
    virtual ~Fila() = default;

    /**
     * @brief Agrega un pasajero a la estructura de espera.
     * @param p Puntero al objeto Pasajero a insertar.
     * @return true si el pasajero fue agregado exitosamente, false en caso contrario.
     */
    virtual bool agregarPasajero(Pasajero* p) = 0;

    /**
     * @brief Extrae y retorna el siguiente pasajero disponible según la política de la fila.
     * @return Puntero al Pasajero extraído, o nullptr si la fila está vacía.
     */
    virtual Pasajero* extraerSiguiente() = 0;

    /**
     * @brief Verifica si la fila no contiene pasajeros actualmente.
     * @return true si la fila está vacía, false si contiene al menos un pasajero.
     */
    virtual bool estaVacia() const = 0;
};

#endif