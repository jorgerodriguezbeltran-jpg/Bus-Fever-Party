// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: test_bus_fever.cpp
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

#include <iostream>
#include <cassert>
#include <vector>
#include "JuegoModel.h"
#include "Tablero.h"
#include "Carro.h"
#include "Bus.h"
#include "PasajeroNormal.h"
#include "PasajeroVIP.h"
#include "FilaEstatica.h"
#include "FilaRotatoria.h"
#include "ZonaParqueo.h"

void testJerarquiaVehiculos() {
    Carro c(1, 0, 0, Orientacion::HORIZONTAL, Color::ROJO);
    assert(c.getId() == 1);
    assert(c.getCapacidad() == 2);
    assert(c.getLargo() == 2);
    assert(!c.estaLleno());
    assert(c.abordarPasajero());
    assert(c.abordarPasajero());
    assert(c.estaLleno());
    assert(!c.abordarPasajero());
    assert(c.calcularBonificacion() == 100);

    Bus b(2, 1, 1, 3, Orientacion::VERTICAL, Color::AZUL, 4);
    assert(b.getCapacidad() == 4);
    assert(b.getLargo() == 3);
    for (int i = 0; i < 4; ++i) assert(b.abordarPasajero());
    assert(b.estaLleno());
    assert(b.calcularBonificacion() == 400);
    std::cout << "[OK] testJerarquiaVehiculos\n";
}

void testPolimorfismoPasajeros() {
    Carro carroRojo(1, 0, 0, Orientacion::HORIZONTAL, Color::ROJO);
    Carro carroAzul(2, 2, 0, Orientacion::HORIZONTAL, Color::AZUL);

    Pasajero* pNormal = new PasajeroNormal(Color::ROJO);
    Pasajero* pVip = new PasajeroVIP(Color::VERDE);

    assert(pNormal->puedeAbordar(carroRojo) == true);
    assert(pNormal->puedeAbordar(carroAzul) == false);
    assert(pVip->puedeAbordar(carroRojo) == true);
    assert(pVip->puedeAbordar(carroAzul) == true);

    carroRojo.abordarPasajero();
    carroRojo.abordarPasajero();
    assert(pNormal->puedeAbordar(carroRojo) == false);
    assert(pVip->puedeAbordar(carroRojo) == false);

    delete pNormal;
    delete pVip;
    std::cout << "[OK] testPolimorfismoPasajeros\n";
}

void testFilasYRotacion() {
    FilaEstatica fe;
    assert(fe.estaVacia());
    fe.agregarPasajero(new PasajeroNormal(Color::ROJO));
    fe.agregarPasajero(new PasajeroVIP(Color::AZUL));
    assert(!fe.estaVacia());

    FilaRotatoria fr(4);
    assert(fr.estaVacia());
    assert(fr.tieneEspacio());

    Pasajero* p1 = fe.extraerSiguiente();
    Pasajero* p2 = fe.extraerSiguiente();
    assert(fe.estaVacia());

    assert(fr.insertarPasajero(p1));
    assert(fr.insertarPasajero(p2));
    assert(fr.obtenerEnEmbarque() == p1);

    fr.rotar();
    assert(fr.obtenerEnEmbarque() == p2);

    Pasajero* removido = fr.removerEnEmbarque();
    assert(removido == p2);
    delete removido;

    fr.rotar();
    fr.rotar();
    fr.rotar();
    assert(fr.obtenerEnEmbarque() == p1);
    delete fr.removerEnEmbarque();
    assert(fr.estaVacia());
    std::cout << "[OK] testFilasYRotacion\n";
}

void testTableroYColisiones() {
    Tablero tab(6, 6);
    Carro* c1 = new Carro(1, 0, 0, Orientacion::HORIZONTAL, Color::ROJO);
    Carro* c2 = new Carro(2, 0, 3, Orientacion::HORIZONTAL, Color::AZUL);

    tab.agregarVehiculo(c1);
    tab.agregarVehiculo(c2);

    assert(tab.buscarVehiculoPorId(1) == c1);
    assert(tab.buscarVehiculoPorId(2) == c2);
    assert(tab.caminoDespejadoHastaSalida(c1) == false);
    assert(tab.caminoDespejadoHastaSalida(c2) == true);

    tab.removerVehiculo(c2);
    delete c2;
    assert(tab.caminoDespejadoHastaSalida(c1) == true);
    std::cout << "[OK] testTableroYColisiones\n";
}

void testZonaParqueo() {
    ZonaParqueo zp(4);
    assert(!zp.estaLlena());
    std::vector<Vehiculo*> creados;
    for (int i = 1; i <= 4; ++i) {
        Vehiculo* c = new Carro(i, i, 0, Orientacion::HORIZONTAL, Color::ROJO);
        creados.push_back(c);
        assert(zp.agregarVehiculo(c) == true);
    }
    assert(zp.estaLlena());

    Vehiculo* extra = new Carro(5, 5, 0, Orientacion::HORIZONTAL, Color::AZUL);
    assert(zp.agregarVehiculo(extra) == false);
    delete extra;

    for (Vehiculo* v : creados) {
        zp.removerVehiculo(v);
        delete v;
    }
    assert(!zp.estaLlena());
    std::cout << "[OK] testZonaParqueo\n";
}

void testFlujoCompletoNivel1() {
    JuegoModel model;
    assert(model.cargarNivel("nivel1.txt") == true);
    assert(!model.estaTerminado());

    assert(model.moverVehiculoAParqueo(3) == true);
    assert(model.moverVehiculoAParqueo(1) == true);
    assert(model.moverVehiculoAParqueo(2) == true);

    assert(model.estaTerminado() == true);
    assert(model.esVictoria() == true);
    assert(model.getPuntaje() == 600);
    std::cout << "[OK] testFlujoCompletoNivel1 (Puntaje = " << model.getPuntaje() << ")\n";
}

int main() {
    std::cout << "=== EJECUTANDO SUITE DE PRUEBAS UNITARIAS: BUS FEVER PARTY! ===\n";
    testJerarquiaVehiculos();
    testPolimorfismoPasajeros();
    testFilasYRotacion();
    testTableroYColisiones();
    testZonaParqueo();
    testFlujoCompletoNivel1();
    std::cout << "=== TODAS LAS PRUEBAS PASARON EXITOSAMENTE (6/6) ===\n";
    return 0;
}
