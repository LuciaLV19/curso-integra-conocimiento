#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include "EstacionAmbiental.h"

EstacionAmbiental estacion(4, 35);

WiFiClientSecure clienteSeguro;

const char* ssid = "Aulas"; //"NOMBRE_WIFI";
const char* password = "Roboute.87"; //"CLAVE_WIFI";
String writeApikey = "FQY3DGG25E0YZP3J";

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println(WiFi.localIP());
  configTime(0, 0, "pool.ntp.org");
  clienteSeguro.useBuiltinCACertBundle();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(5000);
    return;
  }

  Serial.println("Pasó conexión");

  int luz = estacion.leerLuz();
  float temperatura = estacion.leerTemperatura();
  if(isnan(temperatura)) {
    delay(20000);
    return;
  }

  String url = String("https://api.thingspeak.com/update") +
  "?api_key=" + writeApikey +
  "&field1=" + String(luz) +
  "&field2=" + String(temperatura);

  HTTPClient http;
  http.begin(clienteSeguro, url);
  int codigoHttp = http.GET();
  if (codigoHttp > 0) {
    Serial.print("Código HTTP: ");
    Serial.println(codigoHttp);
    Serial.print("Respuesta: ");
    Serial.println(http.getString());
  } else {
    Serial.print("Error en petición HTTP: ");
    Serial.println(codigoHttp);
  }

  http.end();
  delay(20000);
}


