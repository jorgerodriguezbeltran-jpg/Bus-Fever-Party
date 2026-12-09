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
  TARJETA CRC - Clase: FilaEstatica
  ==============================================================================
  Responsabilidades:
  - Almacenar la cola inicial de pasajeros del nivel bajo política FIFO.
  - Suministrar pasajeros hacia la FilaRotatoria conforme se desocupan asientos.

  Colaboradores:
  - Fila, Pasajero
  ==============================================================================
*/

#ifndef FILAESTATICA_H
#define FILAESTATICA_H

#include <queue>
#include "Fila.h"
#include "Pasajero.h"

/**
 * @class FilaEstatica
 * @brief Fila de espera inicial de pasajeros con comportamiento FIFO (First-In, First-Out).
 */
class FilaEstatica : public Fila {
private:
    std::queue<Pasajero*> colaPasajeros;

public:
    /**
     * @brief Constructor por defecto de FilaEstatica.
     */
    FilaEstatica();

    /**
     * @brief Destructor que libera la memoria de los pasajeros restantes en la cola.
     */
    ~FilaEstatica() override;

    /**
     * @brief Inserta un pasajero al final de la cola FIFO.
     * @param p Puntero al pasajero a agregar.
     * @return true si el puntero es válido y fue encolado, false si es nullptr.
     */
    bool agregarPasajero(Pasajero* p) override;

    /**
     * @brief Extrae y retorna el pasajero ubicado al frente de la cola.
     * @return Puntero al pasajero extraído, o nullptr si la cola está vacía.
     */
    Pasajero* extraerSiguiente() override;

    /**
     * @brief Consulta si la cola de espera se encuentra vacía.
     * @return true si no hay pasajeros pendientes, false en caso contrario.
     */
    bool estaVacia() const override;

    /**
     * @brief Obtiene la cantidad de pasajeros que permanecen en la fila estática.
     * @return Número entero de pasajeros en cola.
     */
    int getCantidadRestante() const;
};

#endif