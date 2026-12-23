#define PIN_ANALOG_IN 4  //Número de pin
#define VIN 3.3           //Voltaje de alimentación
#define TAB '\t'          //Tabulador

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  int adcValue = analogRead(PIN_ANALOG_IN);
  float voltaje = adcValue * VIN / 4095.0;
  float resistencia = (VIN - voltaje) * 10000 /voltaje;
  float tempK = 1.0 / (log (resistencia / 10000)/ 3950 + 1.0 / 298.15);
  float tempC = tempK - 273.15; //- temperatura en C
  Serial.print("ADC value : ");
  Serial.print(adcValue);
  Serial.print(TAB);
  Serial.print("Voltaje : ");
  Serial.print(voltaje);
  Serial.print(TAB);
  Serial.print("Temperatura: ");
  Serial.print(tempC);
  delay(1000);
}
