# Diagrama de Clases UML v2.0 — Bus Fever Party!

```mermaid
classDiagram
    direction TB

    class Color {
        <<enumeration>>
        ROJO
        AZUL
        VERDE
        AMARILLO
        MORADO
    }

    class Orientacion {
        <<enumeration>>
        HORIZONTAL
        VERTICAL
    }

    class Vehiculo {
        <<abstract>>
        #int id
        #int fila
        #int columna
        #int largo
        #Orientacion orientacion
        #Color color
        #int capacidad
        #int pasajerosActuales
        +estaLleno() bool
        +abordarPasajero() bool
        +calcularBonificacion()* int
        +obtenerTipo()* string
    }

    class Carro {
        +calcularBonificacion() int
        +obtenerTipo() string
    }

    class Bus {
        +calcularBonificacion() int
        +obtenerTipo() string
    }

    class Pasajero {
        <<abstract>>
        #Color color
        +getColor() Color
        +puedeAbordar(Vehiculo&)* bool
        +obtenerTipo()* string
    }

    class PasajeroNormal {
        +puedeAbordar(Vehiculo&) bool
        +obtenerTipo() string
    }

    class PasajeroVIP {
        +puedeAbordar(Vehiculo&) bool
        +obtenerTipo() string
    }

    class Tablero {
        -int filas
        -int columnas
        -vector~Vehiculo*~ vehiculos
        +agregarVehiculo(Vehiculo*) bool
        +removerVehiculo(Vehiculo*) void
        +buscarVehiculoPorId(int) Vehiculo*
        +caminoDespejadoHastaSalida(Vehiculo*) bool
    }

    class ZonaParqueo {
        -int capacidadMaxima
        -vector~Vehiculo*~ vehiculosEstacionados
        +agregarVehiculo(Vehiculo*) bool
        +removerVehiculo(Vehiculo*) void
        +estaLlena() bool
    }

    class FilaEstatica {
        -queue~Pasajero*~ cola
        +agregarPasajero(Pasajero*) void
        +extraerSiguiente() Pasajero*
        +estaVacia() bool
    }

    class FilaRotatoria {
        -int capacidad
        -int posicionEmbarque
        -vector~Pasajero*~ asientos
        +insertarPasajero(Pasajero*) bool
        +obtenerEnEmbarque() Pasajero*
        +removerEnEmbarque() Pasajero*
        +rotar() void
        +estaVacia() bool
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