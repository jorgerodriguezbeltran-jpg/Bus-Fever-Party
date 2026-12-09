Bus Fever Party! 

**Curso:** Fundamentos de Programación Orientada a Objetos (FPOO)  
**Institución:** Universidad del Valle — Facultad de Ingeniería  
**Lenguaje y Estándar:** C++17  
**Repositorio GitHub:** https://github.com/jorgerodriguezbeltran-jpg/Bus-Fever-Party  
**Fecha:** 08/12/2026  

---

## Integrantes del Grupo

| Estudiante | Código | Correo Institucional |
| :--- | :--- | :--- |
| **Samuel Martínez Muñoz** | 202535015 | samuel.martinez.munoz@correounivalle.edu.co |
| **Sofia Montealegre Polanco** | 202129809 | sofia.montealegre@correounivalle.edu.co |
| **Samuel Tellez Caicedo** | 202540928 | samuel.tellez@correounivalle.edu.co |
| **Alejandro Murillo Renteria** | 202538979 | alejandro.murillo@correounivalle.edu.co |
| **Jorge Andres Rodriguez Beltran** | 202618237 | jorge.rodriguez.beltran@correounivalle.edu.co |

---

## 1. Descripción del Problema y Arquitectura MVC

**Bus Fever Party! FPOO-C++ Edition** modela un entorno de tráfico congestionado sobre una cuadrícula (*grid*) y un sistema encadenado de espera y embarque de pasajeros (`FilaEstatica` → `FilaRotatoria` → `Vehiculo`). El software está desacoplado estrictamente bajo el patrón arquitectónico **Modelo–Vista–Controlador (MVC)**:

* **Modelo (`src/model/`):** Encapsula el estado de la partida, la carga de niveles desde archivos planos (`.txt`) y todas las reglas de negocio mediante las clases `Tablero`, `Vehiculo` (`Carro`, `Bus`), `Pasajero` (`PasajeroNormal`, `PasajeroVIP`), `Fila` (`FilaEstatica`, `FilaRotatoria`), `ZonaParqueo` y `JuegoModel`, sin dependencias de entrada/salida por consola.
* **Vista (`src/view/`):** La clase `JuegoView` gestiona exclusivamente la representación visual en consola, renderizando el tablero, la zona de parqueo (4 cupos), el turno actual de embarque en la fila rotatoria, la cantidad de pasajeros en la fila estática y el puntaje acumulado.
* **Controlador (`src/controller/`):** La clase `JuegoController` actúa como intermediario entre la interacción del usuario y la lógica de dominio, validando la selección de vehículos y disparando las actualizaciones entre `JuegoModel` y `JuegoView`.

---

## 2. Requerimientos e Historias de Usuario (HU)

| ID | Historia de Usuario | Criterios de Aceptación | Implementación Técnica en C++ |
| :--- | :--- | :--- | :--- |
| **HU-01** | **Carga de Niveles:** Como jugador, quiero elegir entre 3 niveles para cargar dinámicamente tablero, vehículos y pasajeros desde archivos `.txt`. | 1. Lectura válida desde rutas relativas (`niveles/nivel1.txt` a `nivel3.txt`).<br>2. Instanciación dinámica de `Carro`, `Bus`, `PasajeroNormal` y `PasajeroVIP`. | `JuegoModel::cargarNivel()` y parsing de enumeraciones `Color` y `Orientacion`. |
| **HU-02** | **Desplazamiento a Parqueo:** Como jugador, quiero seleccionar el ID de un vehículo para moverlo en su eje hacia la Zona de Parqueo si su camino está libre. | 1. El vehículo solo sale si no hay colisiones hasta el borde.<br>2. La `ZonaParqueo` debe tener menos de 4 vehículos estacionados. | `Tablero::caminoDespejadoHastaSalida()` y `JuegoController::seleccionarYMoverVehiculo()`. |
| **HU-03** | **Gestión de Filas y Embarque:** Como jugador, quiero que los pasajeros aborden vehículos de su color y que la fila circular rote cuando no haya coincidencia. | 1. Abordaje automático cuando `puedeAbordar()` es verdadero.<br>2. Rotación circular en `FilaRotatoria` y recarga desde `FilaEstatica` (FIFO). | `FilaEstatica`, `FilaRotatoria` y `JuegoModel::ejecutarCicloAbordaje()`. |
| **HU-04** | **Pasajeros VIP y Bonificaciones:** Como jugador, quiero que los pasajeros VIP aborden cualquier vehículo libre otorgando mayor puntaje y bonificación al llenar vehículos. | 1. `PasajeroVIP` actúa como comodín de color (250 pts vs 100 pts normal).<br>2. Despacho automático de vehículos llenos con bono (+100 `Carro`, +400 `Bus`). | Polimorfismo en `Pasajero::puedeAbordar()`, `getPuntosAbordaje()` y `Vehiculo::calcularBonificacion()`. |

---

## 3. Tarjetas CRC (Class–Responsibility–Collaborator)

| Clase | Capa | Responsabilidades Principales | Colaboradores |
| :--- | :--- | :--- | :--- |
| **`Vehiculo`** *(Abstracta)* | Modelo | Definir contrato base para vehículos (`getType()`, `calcularBonificacion()`), gestionar posición $(X,Y)$, orientación, color y ocupación. | `Color`, `Orientacion` |
| **`Carro` / `Bus`** | Modelo | Especializar `Vehiculo`: `Carro` (largo 2, cap. 2, bono 100) y `Bus` (largo y capacidad parametrizables, bono 400). | `Vehiculo` |
| **`Pasajero`** *(Abstracta)* | Modelo | Definir contrato polimórfico de abordaje (`puedeAbordar()`), identificación (`getTipo()`) y puntaje (`getPuntosAbordaje()`). | `Color`, `Vehiculo` |
| **`PasajeroNormal` / `PasajeroVIP`** | Modelo | `PasajeroNormal` exige coincidencia exacta de color (100 pts); `PasajeroVIP` aborda cualquier vehículo con cupo (250 pts). | `Pasajero`, `Vehiculo` |
| **`Fila`** *(Abstracta)* | Modelo | Definir operaciones comunes de cola (`agregarPasajero()`, `extraerSiguiente()`, `estaVacia()`). | `Pasajero` |
| **`FilaEstatica` / `FilaRotatoria`** | Modelo | `FilaEstatica` gestiona la cola inicial FIFO; `FilaRotatoria` administra el carrusel circular de embarque y su rotación. | `Fila`, `Pasajero` |
| **`Tablero`** | Modelo | Administrar la matriz $N \times M$, buscar vehículos por ID, detectar colisiones y validar trayectorias despejadas. | `Vehiculo` |
| **`ZonaParqueo`** | Modelo | Controlar estrictamente las 4 bahías de estacionamiento para embarque y liberar cupos al despachar vehículos llenos. | `Vehiculo` |
| **`JuegoModel`** | Modelo | Orquestar la carga de niveles `.txt`, el ciclo de abordaje polimórfico, el puntaje acumulado y las condiciones de victoria/derrota. | `Tablero`, `ZonaParqueo`, `FilaEstatica`, `FilaRotatoria` |
| **`JuegoView`** | Vista | Renderizar en consola el menú principal, cuadrícula, estado de parqueo, filas de espera y puntaje. | `JuegoModel` |
| **`JuegoController`** | Controlador | Capturar y validar comandos del usuario, invocar movimientos en el modelo y actualizar la vista. | `JuegoModel`, `JuegoView` |

---

## 4. Aplicación de los Pilares de la POO

1. **Abstracción:**