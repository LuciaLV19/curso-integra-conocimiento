#include <math.h>

class EstacionAmbiental {
  private:
    int pinLuz;
    int pinTemp;

  public:
    EstacionAmbiental(int pinLuz, int pinTemp)
      : pinLuz(pinLuz), pinTemp(pinTemp) {}

    int leerLuz();
    float leerTemperatura();
    void mostrarDatos();
};

int EstacionAmbiental::leerLuz() {
  return analogRead(pinLuz);
}

float EstacionAmbiental::leerTemperatura() {
  int adc = analogRead(pinTemp);
  float v = (adc / 4095.0f) * 3.3f;

  if (v >= 3.29f || v <= 0.001f) {
    return NAN;
  }

  float rt = 10.0f * (3.3f - v) / v;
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

EstacionAmbiental estacion(4, 35);

void setup() {
  Serial.begin(115200);
#if defined(ARDUINO_ARCH_ESP32)
  analogReadResolution(12);
  analogSetPinAttenuation(35, ADC_11db);
  analogSetPinAttenuation(4, ADC_11db);
#endif
}

void loop() {
  estacion.mostrarDatos();
  delay(1000);
}