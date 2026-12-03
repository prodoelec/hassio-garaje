
#include <Ticker.h>
#include <EEPROM.h>
#include <ESP8266WiFi.h>
#include <DNSServer.h>
#include <ESP8266WebServer.h>
#include <WiFiManager.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <debug.h>

/*************************************************************************
/ Definición del dispositivo
**************************************************************************/
#define HOSTNAME       "garaje-" 
#define IDENTIFIERS     MAC
#define NAME_DEVICE    "puerta_garaje_" + MAC
#define MANUFACTURER   "Prodoelec"
#define MODEL          "Prodo-5450"
#define SW_VERSION     "1.0"

/*************************************************************************
/ Definición de los topics de configuración en Home Assistant
**************************************************************************/
#define TOPIC_CONFIG_0 "homeassistant/status"
#define TOPIC_CONFIG_1 "homeassistant/switch/"        + MAC + "_1/config"
#define TOPIC_CONFIG_2 "homeassistant/switch/"        + MAC + "_2/config" 
#define TOPIC_CONFIG_3 "homeassistant/sensor/"        + MAC + "_3/config"
#define TOPIC_CONFIG_4 "homeassistant/binary_sensor/" + MAC + "_4/config"

/*************************************************************************
/ Definición de los topics de suscripción
**************************************************************************/
#define TOPIC_COMMAND  MAC + "/set"

/*************************************************************************
/ Definición de los topics de publicación
**************************************************************************/
#define TOPIC_STATE    MAC + "/state"

#define MODE_AP       0     // Modo punto de acceso estación Wifi
#define MODE_STA      1     // Modo cliente estación Wifi
#define LED_WIFI_AP   0.1   // Tiempo parpadeo led modo AP segundos
#define LED_WIFI_STA  0.6   // Tiempo parpadeo led modo STA segundos
#define CONNECT_DELAY 5000  // Tiempo de espera para reconexión Wifi

/*******************************************************************
/ Configurador del broker 
********************************************************************/
/*
#define SERVER_MQTT "192.168.1.2"
#define USER_MQTT   "hassio"
#define PASSWD_MQTT "hassio"
*/

#define SERVER_MQTT "10.10.10.2"
#define USER_MQTT   "hassio"
#define PASSWD_MQTT "hassio"

/*******************************************************************
/ Definición de funciones
********************************************************************/
void blink_wifi();
void callback(char* _topic, byte* _data, unsigned int _length);
bool connect_wifi();
bool connect_mqtt();
void suscribe(String _topic);
void suscribe_topic();
void device_begin(int _ledmqqt, int _ledwifi, int _reset);
void send_topic();
void refresh();
void host_name();
void state(bool _aTotal, bool _aPeatonal, String _estado, bool _celula);
void discovery();

/*************************************************************************
/ Variables globales
**************************************************************************/
String mqtt_server = SERVER_MQTT;  // Servidor mqtt
String mqtt_user   = USER_MQTT;    // Usuario servidor mqtt
String mqtt_pass   = PASSWD_MQTT;  // Contraseña servidor mqtt
String payload;                    // Datos enviados/recibidos
String topic;                      // Topico actual
String MAC;                        // Mac del ESP
String hostname;                   // Nombre en la red del módulo
int    ledwifi;                    // Pin control led Wifi
int    ledmqtt;                    // Pin control led Mqtt
int    pulsReset;                  // Pin pulsador de reset
bool   wifiMode;

Ticker blink;                      // Crea objeto parpadeo led Wifi

/*************************************************************************
/ Función parpadeo led Wifi
**************************************************************************/
void blink_wifi()
{
  digitalWrite(ledwifi,!digitalRead(ledwifi));
}

/*************************************************************************
/ Función para la recepción de mensajes Mqtt en los tópicos suscritos
**************************************************************************/
void callback(char* _topic, byte* _data, unsigned int _length) 
{
  payload = "";
  topic   = "";
  topic   = _topic;
  
  DEBUGPRINT("*MQTT: [");
  DEBUGPRINT(topic);
  DEBUGPRINT("] ");

  for (unsigned int i=0; i<_length; i++) 
    {
    payload += (char)_data[i];
    }
  
  DEBUGPRINT(payload);
  DEBUGPRINTLN();

  if (topic == TOPIC_CONFIG_0 && payload == "online")
    {
      //digitalWrite(ledmqtt,HIGH);
      discovery();
      DEBUGPRINTLN("*MQTT: Home Assistant OK !!!");
    }

  if (topic == TOPIC_CONFIG_0 && payload == "offline")
    {
      //digitalWrite(ledmqtt,LOW);
      DEBUGPRINTLN("*MQTT: Home Assistant fuera de línea");
    }
}

WiFiClient espClient;
PubSubClient client(SERVER_MQTT, 1883, callback, espClient);
WiFiManager wm; // global wm instance

/*************************************************************************
/ Interrupción RESET es necesario asignarla a la RAM con la instrucción
/ "IRAM_ATTR" para que funcione, y el micro no se cuelgue
/ si el tiempo de pulsación es menor al definido en "TEMP_MODO_AP" s
/ se reinicia si es mayor al tiempo definido en en "TEMP_MODO_AP" el
/ módulo pasa a modo punto de acceso
**************************************************************************/
void IRAM_ATTR reset()
{
  detachInterrupt(pulsReset);
  wm.erase();
  attachInterrupt(pulsReset, reset, FALLING);
  ESP.restart();
}

/*************************************************************************
/ Función para la conexión a la Wifi
**************************************************************************/
bool connect_wifi()
{ 
  bool state = false;
  bool res;

  WiFi.mode(WIFI_STA); // explicitly set mode, esp defaults to STA+AP  
  
  host_name();
  
  wm.setHostname(hostname);

  wm.setClass("invert");

  if(wm.getWiFiIsSaved() != true)
    {
      blink.attach(LED_WIFI_AP, blink_wifi); 
      res = wm.startConfigPortal(hostname.c_str());
    } 
  else
    {
      blink.attach(LED_WIFI_STA, blink_wifi); // Tiempo de intento de conexión
      wm.setConnectTimeout(10); // how long to try to connect for before continuing aumentar tiempo
      //wm.setConfigPortalTimeout(30); // auto close configportal after n seconds
      //wm.setCaptivePortalEnable(false); // disable captive portal redirection
      //wm.setAPClientCheck(true); // avoid timeout if client connected to softap
      wm.setEnableConfigPortal(false);
      res = wm.autoConnect(); 
    }

  if(!res)
    {
      DEBUGPRINTLN("Wifi no disponible después de 5 minutos reinicio !!!");
      ESP.restart();
    }
  else
    {
      blink.detach();
      state = true;
      digitalWrite(ledwifi,!state);     
    }      

  return state;
}

/*************************************************************************
/ Función para la conexión al broker MQTT
**************************************************************************/
bool connect_mqtt()
{    
  bool state = false;
  
  if (client.connect((char*) hostname.c_str(), USER_MQTT, PASSWD_MQTT))
    {
      DEBUGPRINT("*MQTT: [");
      DEBUGPRINT(hostname);
      DEBUGPRINTLN("] Conectado a broker MQTT");
      state = true;    
    }
  else
    {     
    //DEBUGPRINT("MQTT> !! Error de conexión al Broker MQTT");
      state = false;
    } 
  
  //digitalWrite(ledmqtt,state); // Invertir estado en producción

  return state;
}

/*************************************************************************
/ Función para la suscripción a los topicos
**************************************************************************/
void suscribe(String _topic)
{  
  client.subscribe((char*) _topic.c_str());
}

/*************************************************************************
/ Función para la suscripción a los topicos
**************************************************************************/
void suscribe_topic()
{
  suscribe(TOPIC_COMMAND);
  suscribe(TOPIC_CONFIG_0);
}

/*************************************************************************
/ Función para la inicialización de la conexion mqtt
**************************************************************************/
void device_begin(int _ledwifi, int _reset)
{
  //ledmqtt       = _ledmqqt;
  ledwifi       = _ledwifi;
  int pulsReset = _reset;
  
  //pinMode(ledmqtt,OUTPUT);
  pinMode(ledwifi,OUTPUT);
  pinMode(_reset,INPUT_PULLUP);

  Serial.begin(115200);

  attachInterrupt(digitalPinToInterrupt(pulsReset), reset, FALLING);

  connect_wifi();

  connect_mqtt();

  if (connect_mqtt())
    {
      discovery();
      suscribe_topic();
    }  
}

/*************************************************************************
/ Función para la publicacion de los topicos 
**************************************************************************/
void send_topic()
{
   if (client.connected()!= true) 
    {
      DEBUG_WIFI("*MQTT: Cliente no conectado");
      return;
    }

   DEBUGPRINT("*MQTT: [");
   DEBUGPRINT(topic);
   DEBUGPRINT("] ");           
   DEBUGPRINTLN(payload);

  client.setBufferSize(550); // Buffer Mqtt de envío
  client.publish((char*) topic.c_str(), (char*) payload.c_str());

  payload = "";
  topic   = "";
}

/*************************************************************************
/ Función de resfresco
**************************************************************************/
void refresh()
{
  client.loop();

  if (WiFi.status() != WL_CONNECTED)
  {
    connect_wifi();
  }

  if (client.connected() != true)
  {
    connect_mqtt();
    suscribe_topic();
  }

}

/*************************************************************************
/ Extraer y configurar nombre del host y mac sin los puntos 
/ El nombre del host sera el definido en HOSTNAME y los 6 últimos
/ digitos de la Mac del esp 8266
**************************************************************************/
void host_name()
{
  MAC = WiFi.macAddress();    // Obtener la Mac del dispositivo
  MAC.replace(":","");        // Quitale los puntos
  String mac_host = MAC;                 // Iguala la mac a mac_host
  mac_host.remove(0,6);            // Extrae los 6 ultimos dígitos
  hostname = HOSTNAME + mac_host;  // Añade al nombre los 6 digitos extraido
}

/*************************************************************************
/ Configuración Json que varía en función del módulo a programar
**************************************************************************/
/*************************************************************************
/ Configuración "interruptor" apertura total
**************************************************************************/
void state(bool _aTotal, bool _aPeatonal, String _estado, bool _celula)
{
  payload = "";
  topic   = "";

  StaticJsonDocument <150> deviceState;

  deviceState["apertura_total"]    = _aTotal;
  deviceState["apertura_peatonal"] = _aPeatonal;
  deviceState["estado"]            = _estado;
  deviceState["celula"]            = _celula;
 
  serializeJson(deviceState, payload);

  topic   = TOPIC_STATE;
 
  send_topic();
}

/*************************************************************************
/ Configuración "interruptor" apertura total
**************************************************************************/
void discovery()
{
  payload = "";
  topic   = "";

  StaticJsonDocument <200> device;

  device["identifiers"]  =  IDENTIFIERS;
  device["name"]         =  NAME_DEVICE;
  device["manufacturer"] =  MANUFACTURER;
  device["model"]        =  MODEL;
  device["sw_version"]   =  SW_VERSION;

  StaticJsonDocument <500> entity1;

  entity1["device"]         = device;
  entity1["name"]           = "Apertura total";
  entity1["unique_id"]      = MAC + "_1";
  entity1["command_topic"]  = MAC + "/set";
  entity1["state_topic"]    = TOPIC_STATE;
  entity1["payload_on"]     = "T_ON";
  entity1["payload_off"]    = "T_OFF";
  entity1["state_on"]       = true;
  entity1["state_off"]      = false;
  entity1["value_template"] = "{{ value_json.apertura_total }}";
  entity1["icon"]           = "mdi:garage-lock";
  entity1["object_id"]      = NAME_DEVICE + "_" + "apertura_total";   

  serializeJson(entity1, payload);  
 
  topic = TOPIC_CONFIG_1;

  send_topic();


/*************************************************************************
/ Configuración "interruptor" apertura peatonal
**************************************************************************/
  payload = "";
  topic   = "";

  StaticJsonDocument <500> entity2;

  entity2["device"]         = device;
  entity2["name"]           = "Apertura peatonal";
  entity2["unique_id"]      = MAC + "_2";
  entity2["command_topic"]  = MAC + "/set";
  entity2["state_topic"]    = TOPIC_STATE;
  entity2["payload_on"]     = "P_ON";
  entity2["payload_off"]    = "P_OFF";
  entity2["state_on"]       = true;
  entity2["state_off"]      = false;
  entity2["value_template"] = "{{ value_json.apertura_peatonal }}";
  entity2["icon"]           = "mdi:garage-lock";
  entity2["object_id"]      = NAME_DEVICE + "_" + "apertura_peatonal"; 
  
  serializeJson(entity2, payload);

  topic = TOPIC_CONFIG_2;

  send_topic();

/*************************************************************************
/ Configuración "sensor" estado puerta
**************************************************************************/
  payload = "";
  topic   = "";

  StaticJsonDocument <500> entity3;
  
  entity3["device"]         = device;
  entity3["name"]           = "Estado";
  entity3["unique_id"]      = MAC + "_3";
  entity3["state_topic"]    = TOPIC_STATE;
  entity3["value_template"] = "{{ value_json.estado }}";
  entity3["icon"]           = "mdi:garage-variant";
  entity3["object_id"]      = NAME_DEVICE + "_" + "estado"; 

  serializeJson(entity3, payload);
  
  topic = TOPIC_CONFIG_3;

  send_topic();

/*************************************************************************
/ Configuración "sensor binario" estado celula fotoelectrica
**************************************************************************/
  payload = "";
  topic   = "";

  StaticJsonDocument <500> entity4;

  entity4["device"]         = device;
  entity4["name"]           = "Celula fotoeléctrica";
  entity4["unique_id"]      = MAC + "_4";
  entity4["state_topic"]    = TOPIC_STATE;
  entity4["payload_on"]     = true;
  entity4["payload_off"]    = false;
  entity4["value_template"] = "{{ value_json.celula }}";
  entity4["device_class"]   = "safety";
  entity4["object_id"]      = NAME_DEVICE + "_" + "celula"; 

  serializeJson(entity4, payload);

  topic = TOPIC_CONFIG_4;

  send_topic();
}
