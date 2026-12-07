// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: Tablero.h
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 02/11/2026

/*
  ==============================================================================
  TARJETA CRC - Clase: Tablero
  ==============================================================================
  Responsabilidades:
  - Gestionar las dimensiones de la cuadrícula de juego (filas x columnas).
  - Almacenar la colección de vehículos activos en el tablero.
  - Verificar la presencia de obstáculos y calcular si la trayectoria recta
    hacia la salida está despejada.

  Colaboradores:
  - Vehiculo
  ==============================================================================
*/

#ifndef TABLERO_H
#define TABLERO_H

#include <vector>
#include "Vehiculo.h"

/**
 * @class Tablero
 * @brief Representa la cuadrícula donde se ubican y desplazan los vehículos.
 */
class Tablero {
private:
    int filas;
    int columnas;
    std::vector<Vehiculo*> vehiculos;

public:
    Tablero(int f, int c);
    ~Tablero();

    int getFilas() const;
    int getColumnas() const;
    const std::vector<Vehiculo*>& getVehiculos() const;

    void agregarVehiculo(Vehiculo* v);
    Vehiculo* buscarVehiculoPorId(int id);
    bool hayVehiculoEn(int f, int c, Vehiculo* ignorar = nullptr) const;
    bool caminoDespejadoHastaSalida(Vehiculo* v) const;
    bool removerVehiculo(Vehiculo* v);
};

#endif