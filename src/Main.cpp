// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: Main.cpp
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

#include <iostream>
#include <string>
#include <limits>
#include "JuegoModel.h"
#include "JuegoView.h"
#include "JuegoController.h"

int main() {
    JuegoModel model;
    JuegoView view;
    JuegoController controller(&model, &view);

    int opcion = 0;
    while (opcion != 2) {
        controller.iniciarJuego();
        if (!(std::cin >> opcion)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (opcion == 1) {
            std::cout << "\nSeleccione el numero de nivel (1, 2 o 3): ";
            int numNivel;
            if (!(std::cin >> numNivel)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            std::string nombreArchivo = "nivel" + std::to_string(numNivel) + ".txt";

            if (model.cargarNivel(nombreArchivo)) {
                std::cout << "\n[OK] " << nombreArchivo << " cargado con exito!\n";

                int idVehiculo = -1;
                while (idVehiculo != 0 && !model.estaTerminado()) {
                    view.mostrarTablero(&model);
                    view.mostrarEstadoParqueoYFilas(&model);

                    std::cout << "\nIngrese el ID del vehiculo a mover (0 para salir al menu): ";
                    if (!(std::cin >> idVehiculo)) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        idVehiculo = -1;
                        continue;
                    }

                    if (idVehiculo > 0) {
                        controller.seleccionarYMoverVehiculo(idVehiculo);
                    }
                }

                if (model.estaTerminado()) {
                    view.mostrarTablero(&model);
                    view.mostrarEstadoParqueoYFilas(&model);
                    if (model.esVictoria()) {
                        std::cout << "\n*** FELICIDADES! HAS GANADO EL NIVEL (Puntaje: "
                                  << model.getPuntaje() << ") ***\n";
                    } else {
                        std::cout << "\n*** GAME OVER: Zona de parqueo llena y sin abordajes posibles ***\n";
                    }
                }
            } else {
                std::cout << "\n[ERROR] No se pudo abrir el archivo: " << nombreArchivo << "\n";
                std::cout << "Asegurese de que el archivo exista en la carpeta niveles/ o en la raiz.\n";
            }
        }
    }

    std::cout << "\nGracias por jugar Bus Fever Party!\n";
    return 0;
}
