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
  TARJETA CRC - Clase: FilaRotatoria
  ==============================================================================
  Responsabilidades:
  - Gestionar el arreglo circular de capacidad fija para el embarque de pasajeros.
  - Rotar las posiciones de los pasajeros y entregar el pasajero ubicado en la
    posición de embarque hacia los vehículos estacionados.

  Colaboradores:
  - Fila, Pasajero
  ==============================================================================
*/

#ifndef FILAROTATORIA_H
#define FILAROTATORIA_H

#include <vector>
#include "Fila.h"
#include "Pasajero.h"

/**
 * @class FilaRotatoria
 * @brief Mecanismo circular de capacidad fija para la entrega de pasajeros a los vehículos.
 */
class FilaRotatoria : public Fila {
private:
    int capacidad;
    int posicionEmbarque;
    std::vector<Pasajero*> asientos;

public:
    /**
     * @brief Construye una fila rotatoria con una capacidad fija de asientos.
     * @param cap Número máximo de espacios en el carrusel (por defecto 4).
     */
    FilaRotatoria(int cap = 4);

    /**
     * @brief Destructor que libera los pasajeros que permanezcan asignados en los asientos.
     */
    ~FilaRotatoria() override;

    /**
     * @brief Implementación polimórfica para insertar un pasajero en el primer asiento libre.
     * @param p Puntero al pasajero a ubicar.
     * @return true si había espacio y se insertó, false si está llena o p es nullptr.
     */
    bool agregarPasajero(Pasajero* p) override;

    /**
     * @brief Implementación polimórfica que extrae el pasajero de la posición de embarque actual.
     * @return Puntero al pasajero extraído, o nullptr si la posición está vacía.
     */
    Pasajero* extraerSiguiente() override;

    /**
     * @brief Verifica si todos los asientos de la fila rotatoria están vacíos.
     * @return true si no hay ningún pasajero en el carrusel, false en caso contrario.
     */
    bool estaVacia() const override;

    /**
     * @brief Inserta un pasajero en el primer asiento disponible.
     * @param p Puntero al pasajero a insertar.
     * @return true si se ubicó correctamente, false si no hay cupo.
     */
    bool insertarPasajero(Pasajero* p);

    /**
     * @brief Consulta sin extraer el pasajero ubicado en la posición actual de embarque.
     * @return Puntero al pasajero en turno, o nullptr si el asiento está libre.
     */
    Pasajero* obtenerEnEmbarque() const;

    /**
     * @brief Retira y retorna el pasajero ubicado en la posición actual de embarque.
     * @return Puntero al pasajero retirado, o nullptr si estaba vacío.
     */
    Pasajero* removerEnEmbarque();

    /**
     * @brief Avanza circularmente el puntero de posición de embarque en una unidad.
     */
    void rotar();

    /**
     * @brief Indica si existe al menos un asiento desocupado en la fila rotatoria.
     * @return true si hay al menos un espacio libre, false si está completamente llena.
     */
    bool tieneEspacio() const;

    /**
     * @brief Retorna la capacidad máxima configurada para la fila rotatoria.
     * @return Capacidad total de asientos.
     */
    int getCapacidad() const;

    /**
     * @brief Retorna el índice actual de la posición de embarque.
     * @return Índice entero entre 0 y capacidad - 1.
     */
    int getPosicionEmbarque() const;

    /**
     * @brief Permite consultar el vector interno de asientos para visualización.
     * @return Referencia constante al vector de punteros de Pasajero.
     */
    const std::vector<Pasajero*>& getAsientos() const;
};

#endif