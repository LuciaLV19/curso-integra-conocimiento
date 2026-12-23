int pinRojo = 25;
int pinVerde = 26;
int pinAzul = 27;

void setup() {
  // put your setup code here, to run once:
  pinMode(pinRojo, OUTPUT);
  pinMode(pinVerde, OUTPUT);
  pinMode(pinAzul, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  //ROJO: STOP (3 SEGUNDOS)
  digitalWrite(pinRojo, LOW);
  digitalWrite(pinVerde, HIGH);
  digitalWrite(pinAzul, HIGH);
  delay(3000);

  //VERDE: STOP (3 SEGUNDOS)
  digitalWrite(pinRojo, HIGH);
  digitalWrite(pinVerde, LOW);
  digitalWrite(pinAzul, HIGH);
  delay(3000);
  
  //AMARILLO: PRECAUCIÓN (1S)
  //ROJO + VERDE = AMARILLO en LED RGB
  digitalWrite(pinRojo, LOW);
  digitalWrite(pinVerde, LOW);
  digitalWrite(pinAzul, HIGH);
  delay(1000);
}
