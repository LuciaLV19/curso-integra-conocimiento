#include "EstacionAmbiental.h"
#include <Arduino.h>
#include <math.h>

EstacionAmbiental::EstacionAmbiental(int pinLuz, int pinTemp)
  : pinLuz(pinLuz), pinTemp(pinTemp) {}

int EstacionAmbiental::leerLuz() {
  return analogRead(pinLuz);
}

float EstacionAmbiental::leerTemperatura() {
  int adc = analogRead(pinTemp);
  float v = (adc / 4095.0f) * 3.3f;

  if (v >= 3.29f || v <= 0.001f) {return NAN;}

  float rt = 10.0f * v / (3.3f - v);
  float tK = 1.0f / (1.0f / 298.15f + logf(rt / 10.0f) / 3950.0f);
  return tK - 273.15f;
}

void EstacionAmbiental::mostrarDatos() {
  Serial.print("Luz: ");
  Serial.println(leerLuz());

  float tempC = leerTemperatura();
  Serial.print("Temperatura: ");
  if (isnan(tempC)) {
    Serial.println("Error/NAN");
  } else {
    Serial.print(tempC, 2);
    Serial.println(" C");
  }
}