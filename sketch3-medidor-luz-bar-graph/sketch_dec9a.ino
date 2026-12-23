// Array con los 5 pines del Bar Graph
int pinesBar[] = {13,12,14,27,26};
int pinLDR = 34; // Fotorresistencia (sólo entrada)
int numLEDs = 5; //Usamos 5 de los 10 LEDs

void setup() {
  Serial.begin(115200);
  // Bucle for para configurar los 5 pines
  for (int i=0; i < numLEDs; i++){
    pinMode (pinesBar[i], OUTPUT);
  }
}

void loop() {
  // 1. Leer la fotorresistencia (0 a 4095)
  int valorLuz = analogRead(pinLDR);
  // 2. Calcular cuantos LEDs encender (Lógica invertida)
  // Poca luz -mas LEDs / Mucha Luz -menos LEDs
  int ledsOn = map(valorLuz, 0, 4095, 0, numLEDs);
  // 3. Encender/apagar cada LED con bucle for
  for (int i=0; i < numLEDs; i++) {
    if (i < ledsOn){
      digitalWrite(pinesBar[i], HIGH);
      // digitalWrite(pinesBar[i], LOW);
    } else {
      digitalWrite(pinesBar[i], LOW);
      // digitalWrite(pinesBar[i], HIGH);
    }
  }
  Serial.print("Luz: "); Serial.print(valorLuz);
  Serial.print(" | LEDs: "); Serial.println(ledsOn);
  delay(3000);
}
