#ifndef ESTACION_AMBIENTAL_H
#define ESTACION_AMBIENTAL_H

class EstacionAmbiental{
  private:
  int pinLuz;
  int pinTemp;

  public:
  EstacionAmbiental(int pinLuz, int pinTemp);
  int leerLuz();
  float leerTemperatura();
  void mostrarDatos();
};

#endif
