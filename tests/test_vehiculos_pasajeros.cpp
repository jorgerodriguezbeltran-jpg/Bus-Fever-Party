// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: <nombre_del_archivo>
// Autores:
//   Samuel Martínez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 202129809 | sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

#include <iostream>
#include <vector>
#include <cassert>
#include "../src/model/Bus.h"
#include "../src/model/Carro.h"
#include "../src/model/PasajeroNormal.h"
#include "../src/model/PasajeroVIP.h"

int main() {
    std::cout << "=== INICIANDO PRUEBAS DE VEHICULOS Y PASAJEROS ===\n";

    // 1. Prueba polimorfismo en Vehiculo (Bus vs Carro)
    std::vector<Vehiculo*> flota;
    flota.push_back(new Bus(1, 0, 0, 3, Orientacion::HORIZONTAL, Color::ROJO, 4));
    flota.push_back(new Carro(2, 2, 1, Orientacion::VERTICAL, Color::AZUL));

    assert(flota[0]->getType() == "Bus");
    assert(flota[0]->calcularBonificacion() == 400); // 100 * 4
    assert(flota[1]->getType() == "Carro");
    assert(flota[1]->calcularBonificacion() == 100); // 50 * 2
    std::cout << "[OK] Polimorfismo en Vehiculo (Bus y Carro) verificado.\n";

    // 2. Prueba polimorfismo en Pasajero (PasajeroNormal vs PasajeroVIP)
    Pasajero* normalRojo = new PasajeroNormal(Color::ROJO);
    Pasajero* vipAzul = new PasajeroVIP(Color::AZUL);

    // El PasajeroNormal rojo solo aborda el Bus rojo, NO el Carro azul
    assert(normalRojo->getTipo() == "Normal");
    assert(normalRojo->puedeAbordar(*flota[0]) == true);
    assert(normalRojo->puedeAbordar(*flota[1]) == false);

    // El PasajeroVIP azul aborda tanto el Bus rojo (comodin) como el Carro azul
    assert(vipAzul->getTipo() == "VIP");
    assert(vipAzul->puedeAbordar(*flota[0]) == true);
    assert(vipAzul->puedeAbordar(*flota[1]) == true);
    std::cout << "[OK] Reglas de abordaje polimorficas (Normal vs VIP) verificadas.\n";

    // 3. Prueba llenado de capacidad del Carro (capacidad = 2)
    assert(flota[1]->abordarPasajero() == true);  // 1/2
    assert(flota[1]->abordarPasajero() == true);  // 2/2 (Lleno)
    assert(flota[1]->estaLleno() == true);
    assert(vipAzul->puedeAbordar(*flota[1]) == false); // Ya no puede abordar porque esta lleno
    std::cout << "[OK] Control de cupo maximo y bloqueo al llenarse verificado.\n";

    // Limpieza de memoria
    delete normalRojo;
    delete vipAzul;
    for (Vehiculo* v : flota) {
        delete v;
    }

    std::cout << "=== TODAS LAS PRUEBAS PASARON EXITOSAMENTE ===\n";
    return 0;
}
