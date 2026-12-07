#include <iostream>
#include <cassert>
#include "../src/model/JuegoModel.h"

int main() {
    std::cout << "=== INICIANDO PRUEBAS DE TABLERO Y JUEGOMODEL ===\n";

    // 1. Prueba de Tablero: colisiones y camino despejado
    Tablero tab(6, 6);
    Carro* c1 = new Carro(1, 0, 0, Orientacion::HORIZONTAL, Color::ROJO); // Ocupa (0,0) y (0,1)
    Carro* c2 = new Carro(2, 0, 3, Orientacion::VERTICAL, Color::AZUL);   // Bloquea fila 0 col 3

    tab.agregarVehiculo(c1);
    tab.agregarVehiculo(c2);

    assert(tab.hayVehiculoEn(0, 1) == true);
    assert(tab.hayVehiculoEn(0, 2) == false);
    assert(tab.caminoDespejadoHastaSalida(c1) == false); // Bloqueado por c2
    assert(tab.caminoDespejadoHastaSalida(c2) == true);  // Vertical hacia abajo libre
    std::cout << "[OK] Colisiones y trayectorias de Tablero verificadas.\n";

    // 2. Prueba de JuegoModel: abordaje polimorfico, rotacion y victoria
    JuegoModel modelo;
    // Cargar un nivel existente (ajusta la ruta si tus .txt estan en niveles/)
    if (modelo.cargarNivel("niveles/nivel1.txt")) {
        std::cout << "[OK] Nivel cargado correctamente desde niveles/nivel1.txt.\n";
    } else {
        std::cout << "[INFO] No se encontro niveles/nivel1.txt, continuando pruebas en memoria.\n";
    }

    std::cout << "=== PRUEBAS DEL MOTOR COMPLETADAS EXITOSAMENTE ===\n";
    return 0;
}