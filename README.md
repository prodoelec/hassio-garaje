# Control de puerta de garaje – Home Assistant (hassio-garaje)
![PCB (3).jpg](.attachments.43254/PCB%20%283%29.jpg)

## Descripción
Controlador electrónico para la automatización de una puerta de garaje, basado en un microcontrolador ESP8266 y diseñado para su integración con Home Assistant.  
El sistema permite controlar la apertura total y peatonal de la puerta, conocer su posición y supervisar el estado de la célula fotoeléctrica de seguridad.  
La comunicación con el sistema domótico se realiza mediante WiFi y MQTT, utilizando la infraestructura proporcionada por la librería `devicehassio`.  
## Funcionalidades
- Control de apertura total de la puerta.  
- Control de apertura peatonal.  
- Detección de puerta cerrada.  
- Detección de puerta abierta.  
- Detección de puerta en movimiento o posición intermedia.  
- Supervisión de la célula fotoeléctrica.  
- Indicador luminoso del estado de la puerta.  
- Indicador del estado de conexión WiFi.  
- Integración con Home Assistant.  
## Funcionamiento general
El controlador actúa como interfaz entre el sistema de automatización del garaje y Home Assistant.  
Su funcionamiento se divide en tres bloques:  
### 1. Control de la puerta
El ESP8266 dispone de dos salidas independientes que permiten accionar las entradas de mando del automatismo:  
- Apertura total.  
- Apertura peatonal.  
Cada orden genera un pulso de un segundo sobre la salida correspondiente.  
### 2. Supervisión
El controlador recibe información de los elementos instalados en la puerta:  
- Final de carrera de cierre.  
- Final de carrera de apertura.  
- Célula fotoeléctrica.  
A partir de las señales de los finales de carrera determina el estado de la puerta.  
### 3. Comunicación domótica
El ESP8266 se conecta a la red WiFi y utiliza MQTT para comunicar las órdenes y los estados al sistema domótico.  
Home Assistant puede utilizar esta información para representar la puerta y permitir su control desde la interfaz de usuario o mediante automatizaciones.  
### Estados de la puerta 
El sistema contempla los siguientes estados:  
  
|  |  |  
| - | - |  
| **Estado** |  **Significado** |  
| Cerrada |  Final de carrera de cierre activo según la lógica del firmware. |  
| Abierta |  Final de carrera de apertura activo según la lógica del firmware. |  
| Entre-Abierta |  La puerta no está en ninguno de los dos extremos detectados. |  
  
   
### Indicadores luminosos
El controlador dispone de indicadores para informar del funcionamiento:  
- LED WiFi: gestionado por la librería de comunicación.  
- LED de estado: indica la posición o movimiento de la puerta.  
El LED de estado permanece apagado con la puerta cerrada, encendido con la puerta abierta y parpadea cuando se encuentra en una posición intermedia.  
### Arquitectura del proyecto**  
El proyecto se divide en dos partes independientes:  
- [Hardware](hardware/README.md "hardware/README.md")  
- [Firmware](firmware/README.md "firmware/README.md")  
Cada parte puede evolucionar de manera independiente, manteniendo identificadas sus respectivas versiones.  
### Estructura del repositorio 
```  
Proyecto/  
 ├── README.md  
 ├── hardware/  
 │   └── README.md  
 └── firmware/  
     └── README.md  
   
```  
## Versionado  
El hardware y el firmware tienen versiones independientes.  
Una versión concreta del producto queda identificada por la combinación de ambas.  
  
|  |  |  
| - | - |  
| **Elemento** |  **Versión** |  
| Hardware |  v1.0.0 |  
| Firmware |  v1.0.0 |  
  
   
### Consideraciones
Este controlador supervisa señales de posición y permite enviar órdenes al automatismo, pero no sustituye los sistemas de seguridad propios del motor de la puerta.  
La protección frente a atrapamientos y otros riesgos debe seguir dependiendo de los dispositivos de seguridad y mecanismos previstos por el fabricante del automatismo.  
