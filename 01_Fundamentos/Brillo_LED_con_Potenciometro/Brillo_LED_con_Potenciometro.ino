int led = 6;
int pot = A0;

int valor;
int brillo;

void setup() {
  pinMode(led, OUTPUT);
}

void loop() {
 valor = analogRead(pot);
 brillo = map(valor, 0, 1023, 0, 255);
 analogWrite(led, brillo);
 delay(100);
}
