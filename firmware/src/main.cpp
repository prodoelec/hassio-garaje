#include <devicehassio.h>

/*************************************************************************
/ Definición salidas
**************************************************************************/
#define LED_WIFI   2  // Led indicador estado conexión Wifi
#define LED_ESTADO 13 // Led indicador estado puerta
#define AP_TOTAL   12 // Control apertura total de la puerta
#define AP_PEATO   16 // Control apertura peatonal de la puerta

/*************************************************************************
/ Definición entradas y tiempos
**************************************************************************/
#define RESET     0     // Pulsador modo fábrica
#define FCC       5     // Final de carrera de cierre de la puerta
#define FCA       4     // Final de carrera de apertura de la puerta
#define CELULA    14    // Celula fotoeléctrica de paso
#define DELAY_LED 500  // Tiempo parpadeo led puerta abierta 1/2 segundo

/*************************************************************************
/ Definición de variables globales
**************************************************************************/
bool   ap_total      = false;
bool   ap_peato      = false;
String estado        = "Cerrada";
bool   celula        = false;
bool   last_ap_total;
bool   last_ap_peato;
String last_estado;
bool   last_celula;  
long   pasado;

/*************************************************************************
/ Definición de funciones
**************************************************************************/
void led_estado(void);  // Función parpadeo led puerta en movimiento
void send_state(void);  // Envío estado al servidor MQTT


/*************************************************************************
/ Parpadeo led puerta en movimiento
**************************************************************************/
void led_estado(void)
{
  if (millis() - pasado > DELAY_LED)
    {
    digitalWrite(LED_ESTADO,!digitalRead(LED_ESTADO));
    pasado = millis();
    }
}

/*************************************************************************
/ Envío estado al servidor MQTT
**************************************************************************/
void send_state(void)
{

  bool flag = false;

  if (ap_total != last_ap_total){last_ap_total = ap_total;flag = true;}
  if (ap_peato != last_ap_peato){last_ap_peato = ap_peato;flag = true;}
  if (estado   != last_estado  ){last_estado   = estado;flag = true;}
  if (celula   != last_celula  ){last_celula   = celula;flag = true;}

  if (flag)
    {
      state(ap_total, ap_peato, estado, celula);
    }    
}

/*************************************************************************
/ Funcion Setup
**************************************************************************/
void setup(void)
{
  pinMode(AP_TOTAL, OUTPUT);
  pinMode(AP_PEATO, OUTPUT);
  pinMode(FCC, INPUT_PULLUP);
  pinMode(FCA, INPUT_PULLUP);
  pinMode(CELULA, INPUT_PULLUP);
  pinMode(LED_ESTADO, OUTPUT);

  device_begin(LED_WIFI,RESET);
}

/*************************************************************************
/ Función principal
**************************************************************************/
void loop(void)
{
  refresh();

  if (payload == "T_ON")
  {
    digitalWrite(AP_TOTAL, HIGH);
    ap_total = true;
    send_state();
    delay(1000);
    digitalWrite(AP_TOTAL, LOW);
    ap_total = false;
    send_state();
  }

  if (payload == "P_ON")
  {
    digitalWrite(AP_PEATO, HIGH);
    ap_peato = true;
    send_state();
    delay(1000);
    digitalWrite(AP_PEATO, LOW);
    ap_peato = false;
    send_state();
  }

  if (digitalRead(FCC)    == HIGH && digitalRead(FCA) == HIGH){estado = "Cerrada";digitalWrite(LED_ESTADO,LOW);}
  if (digitalRead(FCC)    == HIGH && digitalRead(FCA) == LOW){estado = "Abierta";digitalWrite(LED_ESTADO,HIGH);}
  if (digitalRead(FCC)    == LOW  && digitalRead(FCA) == HIGH)
    {
      estado = "Entre-Abierta";
      led_estado();
    }
  
  if (digitalRead(CELULA) == HIGH){celula = true;}else{celula = false;}
 
  send_state();
}
