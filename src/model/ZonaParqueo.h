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
  TARJETA CRC - Clase: ZonaParqueo
  ==============================================================================
  Responsabilidades:
  - Almacenar temporalmente hasta un máximo de 4 vehículos listos para recibir
    pasajeros desde la fila rotatoria.
  - Controlar los cupos disponibles y liberar los vehículos que completen su
    capacidad o al finalizar la partida.

  Colaboradores:
  - Vehiculo
  ==============================================================================
*/

#ifndef ZONAPARQUEO_H
#define ZONAPARQUEO_H

#include <vector>
#include "Vehiculo.h"

/**
 * @class ZonaParqueo
 * @brief Gestiona los espacios temporales de estacionamiento para el abordaje de vehículos.
 */
class ZonaParqueo {
private:
    int maxCapacidad;
    std::vector<Vehiculo*> espacios;

public:
    /**
     * @brief Construye la zona de parqueo con una capacidad máxima de vehículos.
     * @param cap Cantidad máxima de cupos (por defecto 4).
     */
    ZonaParqueo(int cap = 4);

    /**
     * @brief Destructor que libera la memoria de los vehículos estacionados restantes.
     */
    ~ZonaParqueo();

    /**
     * @brief Agrega un vehículo a la zona de parqueo si hay cupo disponible.
     * @param v Puntero al vehículo a estacionar.
     * @return true si el vehículo fue agregado, false si está llena o v es nullptr.
     */
    bool agregarVehiculo(Vehiculo* v);

    /**
     * @brief Retira un vehículo específico de la zona de parqueo sin destruir el puntero.
     * @param v Puntero al vehículo que abandona la zona.
     */
    void removerVehiculo(Vehiculo* v);

    /**
     * @brief Verifica si todos los cupos de la zona de parqueo están ocupados.
     * @return true si alcanzó su capacidad máxima, false si aún hay espacio.
     */
    bool estaLlena() const;

    /**
     * @brief Verifica si no hay ningún vehículo estacionado actualmente.
     * @return true si está vacía, false en caso contrario.
     */
    bool estaVacia() const;

    /**
     * @brief Consulta cuántos cupos libres quedan disponibles.
     * @return Número entero de espacios disponibles.
     */
    int getCuposDisponibles() const;

    /**
     * @brief Retorna la capacidad máxima de la zona de parqueo.
     * @return Capacidad máxima configurada.
     */
    int getMaxCapacidad() const;

    /**
     * @brief Obtiene la lista mutable de vehículos estacionados.
     * @return Referencia al vector de punteros de Vehiculo.
     */
    std::vector<Vehiculo*>& getVehiculos();

    /**
     * @brief Obtiene la lista de solo lectura de vehículos estacionados.
     * @return Referencia constante al vector de punteros de Vehiculo.
     */
    const std::vector<Vehiculo*>& getVehiculos() const;
};

#endif