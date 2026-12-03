# Hardware — Controlador de puerta de garaje

## Descripción

Diseño electrónico del controlador de puerta de garaje basado en un microcontrolador ESP8266.

El hardware proporciona las conexiones necesarias para interactuar con el automatismo de la puerta, recibir las señales de los elementos de supervisión y ejecutar el firmware de control.

El diseño se desarrolla mediante KiCad.

## Bloques funcionales

El hardware se organiza en los siguientes bloques:

### 1. Microcontrolador

El núcleo del sistema es un módulo ESP8266 ESP-12E.

Sus funciones son:

- Ejecutar el firmware.
- Gestionar las entradas y salidas.
- Conectarse a la red WiFi.
- Intercambiar información con el sistema domótico.

### 2. Alimentación

El circuito dispone de una etapa de alimentación para proporcionar la tensión necesaria a la electrónica.

El diseño contempla la alimentación del módulo ESP8266 y de los circuitos auxiliares.

### 3. Entradas

El hardware permite conectar los elementos de supervisión de la puerta:

- Final de carrera de cierre.
- Final de carrera de apertura.
- Célula fotoeléctrica.

Estas señales permiten al microcontrolador conocer el estado de la instalación.

### 4. Salidas de control

El circuito dispone de dos canales de mando:

- Apertura total.
- Apertura peatonal.

Estas salidas permiten enviar órdenes al automatismo de la puerta.

### 5. Indicadores luminosos

El circuito incorpora indicadores luminosos para mostrar información sobre el funcionamiento del controlador.

## Relación entre hardware y firmware

La asignación de señales entre el circuito electrónico y el programa es la siguiente:

| Función | GPIO |
|---|---:|
| LED WiFi | GPIO2 |
| LED estado puerta | GPIO13 |
| Apertura total | GPIO12 |
| Apertura peatonal | GPIO16 |
| Reset / configuración | GPIO0 |
| Final de carrera cierre | GPIO5 |
| Final de carrera apertura | GPIO4 |
| Célula fotoeléctrica | GPIO14 |

Esta tabla permite mantener identificadas las conexiones entre el diseño electrónico y el firmware.

## Diseño electrónico

El proyecto está desarrollado con KiCad.

Los documentos del hardware deben incluir:

- Esquema eléctrico.
- Diseño de PCB.
- Bibliotecas y huellas utilizadas.
- Archivos de fabricación.
- Documentación de montaje.

## Versionado del hardware

El hardware dispone de un versionado independiente del firmware.

Cada revisión de la placa debe quedar identificada para poder relacionar los esquemas, el diseño PCB y los archivos de fabricación con la versión correspondiente.

Ejemplo de organización:

```text
hardware/
├── README.md
├── V1/
│   ├── esquema.kicad_sch
│   ├── placa.kicad_pcb
│   └── fabricacion/
└── V2/
    ├── esquema.kicad_sch
    ├── placa.kicad_pcb
    └── fabricacion/
```

## Historial de revisiones

| Versión | Descripción |
|---|---|
| v1.0.0 | Primera revisión del hardware. |

Actualizar esta tabla con cada nueva revisión de la placa.

## Fabricación y montaje

Antes de fabricar una revisión de la PCB se recomienda comprobar:

- Correspondencia entre esquema y PCB.
- Reglas eléctricas y de diseño.
- Huellas y encapsulados.
- Polaridad de componentes.
- Conectores y asignación de pines.
- Alimentación y tensiones de trabajo.

## Consideraciones

El hardware debe utilizarse junto con el firmware compatible con su revisión.

Cualquier modificación de GPIO, alimentación, conectores o circuitos de entrada y salida debe reflejarse también en la documentación del firmware.
