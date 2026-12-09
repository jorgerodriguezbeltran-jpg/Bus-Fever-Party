# 🚌 Bus Fever Party! — FPOO C++ Edition

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg?logo=c%2B%2B)
![Arquitectura](https://img.shields.io/badge/Arquitectura-MVC-success.svg)
![Principios](https://img.shields.io/badge/Dise%C3%B1o-POO%20%26%20SOLID-orange.svg)
![Estado](https://img.shields.io/badge/Tests-6%2F6%20Passing-brightgreen.svg)

Proyecto de **Segunda Entrega** para el curso **Fundamentos de Programación Orientada a Objetos (FPOO)** — Facultad de Ingeniería, Universidad del Valle.

---

## 📋 Descripción del Proyecto
**Bus Fever Party!** es un juego de lógica espacial y gestión de colas desarrollado en **C++17**. El jugador debe despejar vehículos atrapados en una cuadrícula de tráfico hacia una **Zona de Parqueo** (capacidad máxima de 4 bahías) para embarcar pasajeros provenientes de una **Fila Estática (FIFO)** y una **Fila Rotatoria (carrusel circular)** según su color y tipo (`PasajeroNormal` o `PasajeroVIP`).

---

## 🏗️ Arquitectura MVC y Jerarquías POO

El proyecto está estructurado bajo el patrón **Modelo–Vista–Controlador (MVC)** y aplica los 4 pilares de la POO y los 5 principios **SOLID**:

| Capa / Módulo | Directorio | Clases Principales | Responsabilidad |
| :--- | :--- | :--- | :--- |
| **Modelo** | `src/model/` | `Tablero`, `Vehiculo` (`Carro`, `Bus`), `Pasajero` (`PasajeroNormal`, `PasajeroVIP`), `Fila` (`FilaEstatica`, `FilaRotatoria`), `ZonaParqueo`, `JuegoModel` | Reglas de negocio, colisiones, polimorfismo de abordaje y lectura de niveles `.txt`. |
| **Vista** | `src/view/` | `JuegoView` | Renderizado del tablero, zona de parqueo, filas y mensajes en consola. |
| **Controlador** | `src/controller/` | `JuegoController` | Captura y validación de entrada del usuario y coordinación entre Modelo y Vista. |
| **Pruebas** | `tests/` | `test_bus_fever.cpp` | Suite de 6 pruebas unitarias automatizadas con `assert`. |
| **Documentación** | `docs/` | `INFORME_TECNICO.md`, `UML_v2.md`, Informe PDF | Informe técnico consolidado y Diagrama de Clases UML v2.0. |

---

## ⚙️ Compilación y Ejecución

### Ejecutar el Juego Principal
```bash
g++ -std=c++17 -Wall -Isrc/model -Isrc/view -Isrc/controller src/main.cpp src/model/*.cpp src/view/*.cpp src/controller/*.cpp -o bus_fever
./bus_fever