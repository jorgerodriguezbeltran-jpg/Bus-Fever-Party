# Informe Técnico Consolidado — Bus Fever Party!
**Curso:** Fundamentos de Programación Orientada a Objetos  
**Institución:** Universidad del Valle — Facultad de Ingeniería  
**Fecha:** 08/12/2026  

## Autores
* Samuel Martinez Muñoz (Código: 202535015)
* Sofia Montealegre Polanco (Código: 2129809)
* Samuel Tellez Caicedo (Código: 202540928)
* Alejandro Murillo Renteria (Código: 202538979)
* Jorge Andres Rodriguez Beltran (Código: 202618237)

---

## 1. Descripción del Problema y Arquitectura MVC
**Bus Fever Party!** es un juego de lógica y gestión espacial desarrollado en C++17 bajo el patrón arquitectónico **Modelo–Vista–Controlador (MVC)**:
* **Modelo (`src/model/`):** Encapsula las reglas del dominio (`Tablero`, `Vehiculo`, `Pasajero`, `FilaEstatica`, `FilaRotatoria`, `ZonaParqueo` y `JuegoModel`) sin dependencias de consola.
* **Vista (`src/view/`):** `JuegoView` renderiza la cuadrícula, los vehículos estacionados, el turno de embarque y los mensajes informativos.
* **Controlador (`src/controller/`):** `JuegoController` valida las acciones del jugador y coordina las transiciones entre la Vista y el Modelo.

---

## 2. Pilares de la Programación Orientada a Objetos
1. **Abstracción:** Las clases base abstractas `Vehiculo` y `Pasajero` definen contratos puros (`calcularBonificacion()`, `puedeAbordar()`, `obtenerTipo()`).
2. **Encapsulamiento:** Los atributos internos de `Tablero`, `ZonaParqueo`, `FilaRotatoria` y `JuegoModel` protegen invariantes como el límite de 4 bahías y la no superposición de vehículos.
3. **Herencia:** `Carro` y `Bus` heredan de `Vehiculo`; `PasajeroNormal` y `PasajeroVIP` heredan de `Pasajero`.
4. **Polimorfismo:** Durante `JuegoModel::ejecutarCicloAbordaje()`, se invoca `pasajeroActual->puedeAbordar(*v)` sobre punteros base: `PasajeroNormal` exige coincidencia exacta de color, mientras `PasajeroVIP` aborda cualquier vehículo con cupo disponible; al completarse el cupo, `calcularBonificacion()` asigna 100 puntos (`Carro`) o 400 puntos (`Bus`).

---

## 3. Principios SOLID Aplicados
* **SRP:** Cada clase tiene una única responsabilidad (`Tablero` gestiona geometría/colisiones; `FilaRotatoria` gestiona el arreglo circular; `JuegoView` renderiza).
* **OCP:** Se pueden agregar nuevos subtipos de vehículos o pasajeros sin modificar el algoritmo de abordaje de `JuegoModel`.
* **LSP:** `Carro` y `Bus` sustituyen indistintamente a `Vehiculo*` en `Tablero` y `ZonaParqueo`.
* **ISP:** `FilaEstatica` (cola FIFO) y `FilaRotatoria` (carrusel circular) exponen interfaces separadas acordes a su comportamiento.
* **DIP:** `JuegoModel` opera sobre las abstracciones `Vehiculo` y `Pasajero`.

---

## 4. Validación y Pruebas Unitarias
La suite `tests/test_bus_fever.cpp` valida mediante aserciones (`assert`) las jerarquías polimórficas, el carrusel circular de 4 puestos, la detección de obstrucciones en el tablero, el límite de la zona de parqueo y la resolución completa de un nivel hasta el estado de victoria.
