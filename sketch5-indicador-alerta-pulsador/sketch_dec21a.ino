const int leds [10] = {15,2,0,4,5,18,19,21,22,23};
const int boton = 13;

String nombres [3] = {"NORMAL", "ATENCIÓN", "ALERTA"};
int segmentos[3] = {3, 6, 10};
int estado = 0;
int ultimoLectura = HIGH;
int estadoBoton = HIGH;
unsigned long tiempoCambio = 0;

void setup() {
  Serial.begin(115200);
  pinMode(boton, INPUT);
  for (int i=0; i<10; i++)
    pinMode(leds[i], OUTPUT);
  mostrarNivel();
}

void loop() {
  int lectura = digitalRead(boton);

  //Reinicia el tiempo cuando cambia la lectura
  if(lectura != ultimoLectura) tiempoCambio = millis();

  //Antirrebote: acepta señales estables durante 50ms
  if(millis() - tiempoCambio > 50) {
    if(lectura != estadoBoton) {
      estadoBoton = lectura;
      if(estadoBoton == LOW) {
        estado = (estado + 1) % 3;
        mostrarNivel();
        Serial.print(estado);
        Serial.println(nombres[estado]);
      }
    }
  }
  ultimoLectura = lectura;
}

void mostrarNivel() {
  for (int i=0; i<10; i++)
  digitalWrite(leds[i], i < segmentos[estado]);
}