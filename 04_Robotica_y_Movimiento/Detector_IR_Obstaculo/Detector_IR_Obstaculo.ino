int izq = 9;
int der = 8;

const int irSensorPin = 2;     
       
void setup() {
  // put your setup code here, to run once:
pinMode(irSensorPin, INPUT);
pinMode(izq,OUTPUT);
pinMode(der, OUTPUT);

Serial.begin(9600);

}

void loop() {
  // put your main code here, to run repeatedly:
//digitalWrite(izq, HIGH);
//digitalWrite(der, LOW);
//delay(5000);
//digitalWrite(der, HIGH);
//digitalWrite(izq, LOW);
//delay(5000);

int sensorValue = digitalRead(irSensorPin); // Lee el sensor IR

  if (sensorValue == LOW) {
    // Objeto detectado (algunos sensores retornan LOW al detectar)
    Serial.println("¡Objeto detectado!");
  } else {
    Serial.println("Sin objeto...");
  }
  delay(200); // Espera breve
}
