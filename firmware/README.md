# Firmware — Controlador de puerta de garaje

## Descripción

Firmware desarrollado para un microcontrolador ESP8266, encargado de gestionar el funcionamiento del controlador de puerta de garaje y su integración con Home Assistant.

El programa realiza tres tareas principales:

- Gestionar las órdenes de apertura.
- Leer las señales de los sensores.
- Comunicar el estado del sistema mediante MQTT.

La comunicación y parte de la gestión del dispositivo se delegan en la librería `devicehassio`.

## Plataforma de desarrollo

- Microcontrolador: ESP8266.
- Entorno de desarrollo: PlatformIO.
- Lenguaje: C++.
- Comunicación: WiFi / MQTT.
- Integración domótica: Home Assistant.
- Librería de comunicación: `devicehassio`.

## Asignación de GPIO

| Función | GPIO | Tipo |
|---|---:|---|
| LED WiFi | GPIO2 | Gestionado por librería |
| LED estado puerta | GPIO13 | Salida |
| Apertura total | GPIO12 | Salida |
| Apertura peatonal | GPIO16 | Salida |
| Reset / configuración | GPIO0 | Gestionado por librería |
| Final de carrera cierre (FCC) | GPIO5 | Entrada |
| Final de carrera apertura (FCA) | GPIO4 | Entrada |
| Célula fotoeléctrica | GPIO14 | Entrada |

Las entradas de los finales de carrera y de la célula se configuran con `INPUT_PULLUP`.

## Funcionamiento del programa

### Inicialización

Durante la ejecución de `setup()`:

1. Se configuran las salidas de apertura total y peatonal.
2. Se configuran las entradas de los finales de carrera.
3. Se configura la entrada de la célula fotoeléctrica.
4. Se configura el LED indicador de estado.
5. Se inicializa el dispositivo mediante `device_begin()`.

### Recepción de órdenes

En el bucle principal se ejecuta `refresh()`, encargado de actualizar la comunicación y los datos recibidos.

El firmware reconoce dos órdenes:

| Orden | Acción |
|---|---|
| `T_ON` | Genera un pulso de apertura total. |
| `P_ON` | Genera un pulso de apertura peatonal. |

Cada orden activa la salida correspondiente durante 1000 ms y posteriormente la desactiva.

### Lectura de finales de carrera

El firmware determina el estado de la puerta mediante las señales FCC y FCA.

| FCC | FCA | Estado |
|---|---|---|
| HIGH | HIGH | Cerrada |
| HIGH | LOW | Abierta |
| LOW | HIGH | Entre-Abierta |

La combinación LOW / LOW no tiene un estado específico definido en el código actual.

### Lectura de la célula fotoeléctrica

La entrada CELULA se interpreta de la siguiente manera:

- HIGH: célula activa (`true`).
- LOW: célula inactiva (`false`).

### Indicador de estado

El LED de estado utiliza tres comportamientos:

- Puerta cerrada: apagado.
- Puerta abierta: encendido.
- Puerta en posición intermedia: parpadeo cada 500 ms.

El parpadeo se gestiona mediante `millis()`, evitando utilizar un retardo bloqueante para esta función.

## Comunicación de estados

La función `send_state()` comprueba si ha cambiado alguna de las variables de estado.

Cuando detecta una modificación, ejecuta:

```cpp
state(ap_total, ap_peato, estado, celula);
```

De esta manera se evita enviar repetidamente la misma información cuando no existen cambios.

Las variables comunicadas son:

| Variable | Descripción |
|---|---|
| `ap_total` | Estado de la salida de apertura total. |
| `ap_peato` | Estado de la salida de apertura peatonal. |
| `estado` | Estado detectado de la puerta. |
| `celula` | Estado de la célula fotoeléctrica. |

La implementación de los tópicos MQTT, el formato de publicación y la integración con Home Assistant dependen de la librería `devicehassio`.

## Funciones principales

| Función | Descripción |
|---|---|
| `setup()` | Configuración e inicialización del dispositivo. |
| `loop()` | Bucle principal de funcionamiento. |
| `led_estado()` | Control del indicador luminoso de la puerta. |
| `send_state()` | Comprobación y envío de cambios de estado. |
| `refresh()` | Actualización de la comunicación. |

## Compilación y carga

El proyecto se desarrolla utilizando PlatformIO.

Para compilar y cargar el firmware:

1. Abrir el proyecto en Visual Studio Code.
2. Comprobar la configuración de la placa en `platformio.ini`.
3. Seleccionar el entorno correspondiente.
4. Compilar el proyecto.
5. Conectar el programador o interfaz USB correspondiente.
6. Cargar el firmware en el ESP8266.

## Consideraciones

El firmware genera pulsos de mando de un segundo. No controla directamente el motor ni determina su velocidad.

La posición de la puerta se obtiene exclusivamente mediante las señales de los finales de carrera.

El código actual no define un tratamiento específico para la combinación simultánea LOW / LOW de ambos finales de carrera.

La lógica de comunicación depende de `devicehassio`, por lo que para documentar los tópicos y el descubrimiento MQTT será necesario consultar también esa librería.
