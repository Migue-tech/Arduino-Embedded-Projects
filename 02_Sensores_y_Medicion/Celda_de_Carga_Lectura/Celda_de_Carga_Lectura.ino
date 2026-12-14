const int sensorPin = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int valor = analogRead(sensorPin);
  float voltaje = valor * (5.0 / 1023.0);
  Serial.println(voltaje);
  
  delay(10000); // Espera 15 segundos para cambiar el peso 
}
