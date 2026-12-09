# Informe Técnico Consolidado — Bus Fever Party! (Segunda Entrega)

**Curso:** Fundamentos de Programación Orientada a Objetos (FPOO)  
**Institución:** Universidad del Valle — Facultad de Ingeniería  
**Lenguaje y Estándar:** C++17  
**Repositorio GitHub:** https://github.com/jorgerodriguezbeltran-jpg/Bus-Fever-Party  
**Fecha:** 08/12/2026  

---

## Autores
* **Samuel Martinez Muñoz** — Código: 202535015
* **Sofia Montealegre Polanco** — Código: 2129809
* **Samuel Tellez Caicedo** — Código: 202540928
* **Alejandro Murillo Renteria** — Código: 202538979
* **Jorge Andres Rodriguez Beltran** — Código: 202618237

---

## 1. Descripción del Problema y Arquitectura MVC

**Bus Fever Party! FPOO-C++ Edition** modela un entorno de tráfico congestionado sobre una cuadrícula (*grid*) y un sistema encadenado de espera y embarque de pasajeros (`FilaEstatica` → `FilaRotatoria` → `Vehiculo`). El software está desacoplado estrictamente bajo el patrón arquitectónico **Modelo–Vista–Controlador (MVC)**:

* **Modelo (`src/model/`):** Encapsula el estado de la partida, la carga de niveles desde archivos planos (`.txt`) y todas las reglas de negocio mediante las clases `Tablero`, `Vehiculo` (`Carro`, `Bus`), `Pasajero` (`PasajeroNormal`, `PasajeroVIP`), `Fila` (`FilaEstatica`, `FilaRotatoria`), `ZonaParqueo` y `JuegoModel`, sin dependencias de entrada/salida por consola.
* **Vista (`src/view/`):** La clase `JuegoView` gestiona exclusivamente la representación visual en consola, renderizando el tablero, la zona de parqueo (4 cupos), el turno actual de embarque en la fila rotatoria, la cantidad de pasajeros en la fila estática y el puntaje acumulado.
* **Controlador (`src/controller/`):** La clase `JuegoController` actúa como intermediario entre la interacción del usuario y la lógica de dominio, validando la selección de vehículos y disparando las actualizaciones entre `JuegoModel` y `JuegoView`.

---

## 2. Aplicación de los Pilares de la POO

1. **Abstracción:** Se definieron tres clases base abstractas con métodos virtuales puros (`= 0`) y destructores virtuales que establecen los contratos esenciales del dominio:
   * `Vehiculo`: define `getType()` y `calcularBonificacion()`.
   * `Pasajero`: define `puedeAbordar(const Vehiculo&)`, `getTipo()` y `getPuntosAbordaje()`.
   * `Fila`: define `agregarPasajero(Pasajero*)`, `extraerSiguiente()` y `estaVacia()`.
2. **Encapsulamiento:** Los atributos críticos (`tablero`, `vehiculos`, `espacios`, `asientos`, `colaPasajeros`, `puntaje`, `juegoTerminado`) están declarados como `private` o `protected`. Ninguna clase externa puede violar el límite de 4 cupos de `ZonaParqueo`, alterar el índice circular de `FilaRotatoria` ni superponer vehículos en `Tablero`.
3. **Herencia:** Se implementaron tres jerarquías de especialización en C++:
   * `Vehiculo` ← `Carro` (largo 2, capacidad 2) y `Bus` (largo y capacidad parametrizables).
   * `Pasajero` ← `PasajeroNormal` y `PasajeroVIP`.
   * `Fila` ← `FilaEstatica` (cola FIFO) y `FilaRotatoria` (carrusel circular).
4. **Polimorfismo:** Durante `JuegoModel::ejecutarCicloAbordaje()`, el motor invoca `pasajeroActual->puedeAbordar(*v)` y `pasajeroActual->getPuntosAbordaje()` sobre punteros base `Pasajero*`: `PasajeroNormal` exige coincidencia exacta de color (100 pts), mientras `PasajeroVIP` actúa como comodín abordando cualquier vehículo con cupo libre (250 pts). Asimismo, al despachar un vehículo lleno, `v->calcularBonificacion()` calcula dinámicamente 100 pts para `Carro` y 400 pts para `Bus`.

---

## 3. Principios SOLID Aplicados

* **Single Responsibility Principle (SRP):** Cada clase cumple una única responsabilidad cohesiva (`Tablero` valida geometría y trayectoria libre; `ZonaParqueo` administra los 4 espacios de bahía; `FilaRotatoria` gestiona el desplazamiento circular; `JuegoView` renderiza la interfaz).
* **Open/Closed Principle (OCP):** El ciclo de embarque y despacho en `JuegoModel` está cerrado a modificaciones pero abierto a extensión; incorporar nuevos tipos de vehículos (ej. `Minibus`) o pasajeros especiales no requiere alterar la lógica de abordaje.
* **Liskov Substitution Principle (LSP):** Cualquier instancia de `Carro` o `Bus` sustituye sin efectos colaterales a `Vehiculo*` dentro de `Tablero` y `ZonaParqueo`, al igual que `PasajeroNormal` y `PasajeroVIP` respecto a `Pasajero*`.
* **Interface Segregation Principle (ISP):** La interfaz abstracta `Fila` expone únicamente las operaciones comunes (`agregarPasajero`, `extraerSiguiente`, `estaVacia`), manteniendo los métodos específicos de rotación (`rotar()`, `obtenerEnEmbarque()`) segregados en `FilaRotatoria`.
* **Dependency Inversion Principle (DIP):** `JuegoModel` depende de las abstracciones `Vehiculo` y `Pasajero` en lugar de acoplarse a implementaciones concretas para evaluar reglas de abordaje y bonificaciones.

---

## 4. Persistencia de Niveles y Documentación Técnica

* **Persistencia (`.txt`):** Se diseñaron 3 niveles de dificultad creciente (`niveles/nivel1.txt`, `niveles/nivel2.txt`, `niveles/nivel3.txt`) que definen dimensiones del tablero, flota inicial de vehículos (tipo, color, coordenadas, orientación, largo, capacidad) y bloques secuenciales de pasajeros normales y VIP.
* **Documentación en Código:** Todos los archivos de cabecera (`.h`) cuentan con tarjetas **CRC (Clase, Responsabilidades, Colaboradores)** y comentarios estructurados en formato **Doxygen** (`@class`, `@brief`, `@param`, `@return`).

---

## 5. Diagrama de Clases UML v2.0

```mermaid
classDiagram
    direction TB

    class Color {
        ROJO
        AZUL
        VERDE
        AMARILLO
        MORADO
    }

    class Orientacion {
        HORIZONTAL
        VERTICAL
    }

    class Vehiculo {
        #int id
        #int posX
        #int posY
        #int largo
        #Orientacion orientacion
        #Color color
        #int capacidadMaxima
        #int pasajerosActuales
        +abordarPasajero() bool
        +estaLleno() bool
        +getType()* string
        +calcularBonificacion()* int
    }

    class Carro {
        +getType() string
        +calcularBonificacion() int
    }

    class Bus {
        +getType() string
        +calcularBonificacion() int
    }

    class Pasajero {
        #Color color
        +getColor() Color
        +puedeAbordar(Vehiculo&)* bool
        +getTipo()* string
        +getPuntosAbordaje()* int
    }

    class PasajeroNormal {
        +puedeAbordar(Vehiculo&) bool
        +getTipo() string
        +getPuntosAbordaje() int
    }

    class PasajeroVIP {
        +puedeAbordar(Vehiculo&) bool
        +getTipo() string
        +getPuntosAbordaje() int
    }

    class Fila {
        +agregarPasajero(Pasajero*)* bool
        +extraerSiguiente()* Pasajero*
        +estaVacia()* bool
    }

    class FilaEstatica {
        -queue~Pasajero*~ colaPasajeros
        +agregarPasajero(Pasajero*) bool
        +extraerSiguiente() Pasajero*
        +estaVacia() bool
        +getCantidadRestante() int
    }

    class FilaRotatoria {
        -int capacidad
        -int posicionEmbarque
        -vector~Pasajero*~ asientos
        +agregarPasajero(Pasajero*) bool
        +extraerSiguiente() Pasajero*
        +estaVacia() bool
        +obtenerEnEmbarque() Pasajero*
        +removerEnEmbarque() Pasajero*
        +rotar() void
        +tieneEspacio() bool
    }

    class Tablero {
        -int filas
        -int columnas
        -vector~Vehiculo*~ vehiculos
        +agregarVehiculo(Vehiculo*) void
        +removerVehiculo(Vehiculo*) bool
        +buscarVehiculoPorId(int) Vehiculo*
        +hayVehiculoEn(int, int, Vehiculo*) bool
        +caminoDespejadoHastaSalida(Vehiculo*) bool
    }

    class ZonaParqueo {
        -int maxCapacidad
        -vector~Vehiculo*~ espacios
        +agregarVehiculo(Vehiculo*) bool
        +removerVehiculo(Vehiculo*) void
        +estaLlena() bool
        +estaVacia() bool
        +getCuposDisponibles() int
    }

    class JuegoModel {
        -Tablero* tablero
        -FilaEstatica* filaEstatica
        -FilaRotatoria* filaRotatoria
        -ZonaParqueo* zonaParqueo
        -int puntaje
        -bool juegoTerminado
        -bool victoria
        +cargarNivel(string) bool
        +moverVehiculoAParqueo(int) bool
        +ejecutarCicloAbordaje() void
        +estaTerminado() bool
        +esVictoria() bool
    }

    class JuegoView {
        +mostrarMenuPrincipal() void
        +mostrarTablero(JuegoModel*) void
        +mostrarEstadoParqueoYFilas(JuegoModel*) void
        +mostrarMensaje(string) void
    }

    class JuegoController {
        -JuegoModel* model
        -JuegoView* view
        +iniciarJuego() void
        +seleccionarYMoverVehiculo(int) void
    }

    Vehiculo <|-- Carro
    Vehiculo <|-- Bus
    Pasajero <|-- PasajeroNormal
    Pasajero <|-- PasajeroVIP
    Fila <|-- FilaEstatica
    Fila <|-- FilaRotatoria

    JuegoModel *-- Tablero
    JuegoModel *-- ZonaParqueo
    JuegoModel *-- FilaEstatica
    JuegoModel *-- FilaRotatoria

    Tablero o-- Vehiculo
    ZonaParqueo o-- Vehiculo
    FilaEstatica o-- Pasajero
    FilaRotatoria o-- Pasajero

    JuegoController --> JuegoModel
    JuegoController --> JuegoView
    JuegoView ..> JuegoModel
```
---

## 6. Validación y Pruebas Unitarias

La suite automatizada en `tests/test_bus_fever.cpp` (compilada con `g++ -std=c++17 -Wall`) valida mediante aserciones (`assert`) el comportamiento integral del sistema:

1. **`testJerarquiaVehiculos`:** Verifica polimorfismo, capacidad y bonificación en `Carro` y `Bus`.
2. **`testPolimorfismoPasajeros`:** Comprueba las reglas de abordaje estricto (`PasajeroNormal`) y comodín (`PasajeroVIP`).
3. **`testFilasYRotacion`:** Valida la extracción FIFO en `FilaEstatica` y el desplazamiento circular en `FilaRotatoria`.
4. **`testTableroYColisiones`:** Verifica la detección de obstáculos y cálculo de trayectoria despejada en `Tablero`.
5. **`testZonaParqueo`:** Comprueba el límite estricto de 4 bahías simultáneas y la liberación al despachar vehículos.
6. **`testFlujoCompletoNivel1`:** Simula una partida completa desde la carga de `niveles/nivel1.txt` hasta alcanzar el estado de victoria (`esVictoria() == true`) con todos los pasajeros embarcados.