// Curso: Fundamentos de Programación Orientada a Objetos
// Archivo: JuegoController.cpp
// Autores:
//   Samuel Martinez Muñoz | Código: 202535015 | samuel.martinez.munoz@correounivalle.edu.co
//   Sofia Montealegre Polanco | Código: 2129809 | Sofia.montealegre@correounivalle.edu.co
//   Samuel Tellez Caicedo | Código: 202540928 | samuel.tellez@correounivalle.edu.co
//   Alejandro Murillo Renteria | Código: 202538979 | alejandro.murillo@correounivalle.edu.co
//   Jorge Andres Rodriguez Beltran | Código: 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co
// Fecha: 08/12/2026

#include "JuegoController.h"

JuegoController::JuegoController(JuegoModel* m, JuegoView* v) : model(m), view(v) {}

void JuegoController::iniciarJuego() {
    if (!model || !view) return;
    view->mostrarMenuPrincipal();
}

void JuegoController::seleccionarYMoverVehiculo(int id) {
    if (!model || !view || !model->getTablero()) return;

    Vehiculo* v = model->getTablero()->buscarVehiculoPorId(id);
    if (v == nullptr) {
        view->mostrarMensaje("No existe ningun vehiculo activo con el ID ingresado.");
        return;
    }

    if (model->getZonaParqueo()->estaLlena()) {
        view->mostrarMensaje("La zona de parqueo esta llena (4/4). No pueden salir mas vehiculos.");
        return;
    }

    if (!model->getTablero()->caminoDespejadoHastaSalida(v)) {
        view->mostrarMensaje("Movimiento bloqueado: hay otro vehiculo obstruyendo la salida.");
        return;
    }

    if (model->moverVehiculoAParqueo(id)) {
        view->mostrarMensaje("Vehiculo desplazado a la zona de parqueo. Ciclo de abordaje ejecutado.");
    } else {
        view->mostrarMensaje("No fue posible mover el vehiculo seleccionado.");
    }
}