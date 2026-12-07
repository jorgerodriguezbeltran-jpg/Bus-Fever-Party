// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: Vehiculo.h
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 07/12/2026

/*
  ==============================================================================
  TARJETA CRC - Clase: Vehiculo (Abstracta)
  ==============================================================================
  Responsabilidades:
  - Servir de clase base abstracta para todos los vehículos de la cuadrícula.
  - Almacenar coordenadas, orientación, tamaño, color y cupo de pasajeros.
  - Controlar el incremento de pasajeros y determinar si el vehículo está lleno.
  - Definir la interfaz polimórfica de tipo y bonificación por despacho.

  Colaboradores:
  - Enums (Orientacion, Color)
  ==============================================================================
*/
#ifndef VEHICULO_H
#define VEHICULO_H

#include <string>
#include "Enums.h"

/**
 * @class Vehiculo
 * @brief Clase abstracta base que representa cualquier vehículo en el juego.
 */
class Vehiculo {
protected:
    int id;
    int posX;
    int posY;
    int largo;
    Orientacion orientacion;
    Color color;
    int capacidadMaxima;
    int pasajerosActuales;

public:
    /**
     * @brief Constructor base de Vehiculo.
     */
    Vehiculo(int idVal, int x, int y, int l, Orientacion o, Color c, int cap);

    /**
     * @brief Destructor virtual por defecto para asegurar liberación polimórfica.
     */
    virtual ~Vehiculo() = default;

    /**
     * @brief Retorna el tipo concreto de vehículo.
     */
    virtual std::string getType() const = 0;

    /**
     * @brief Calcula la bonificación de puntaje polimórfica al despachar el vehículo.
     */
    virtual int calcularBonificacion() const = 0;

    /**
     * @brief Incrementa el conteo de pasajeros si hay espacio libre.
     * @return true si se pudo abordar, false si ya estaba lleno.
     */
    bool abordarPasajero();

    /**
     * @brief Revisa si el vehículo alcanzó su capacidad máxima.
     */
    bool estaLleno() const;

    // --- Getters Principales ---
    int getId() const;
    Color getColor() const;
    int getPosX() const;
    int getPosY() const;
    int getLargo() const;
    Orientacion getOrientacion() const;
    int getPasajerosActuales() const;
    int getCapacidadMaxima() const;

    // --- Métodos Alias (compatibilidad directa con JuegoView) ---
    int getX() const;
    int getY() const;
    int getCapacidad() const;
    int getPasajerosAbordo() const;

    // --- Setters ---
    void setPosX(int x);
    void setPosY(int y);
};

#endif