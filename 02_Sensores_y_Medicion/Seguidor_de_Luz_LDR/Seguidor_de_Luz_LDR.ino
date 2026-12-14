#include <Servo.h>

Servo servo;
int LDR1 = A0;  // LDR izquierdo
int LDR2 = A1;  // LDR derecho
int pos = 90;   // Posición inicial del servo

void setup() {
  servo.attach(9);
  servo.write(pos);
  Serial.begin(9600);
}

void loop() {
  int val1 = analogRead(LDR1);
  int val2 = analogRead(LDR2);
  int diff = val1 - val2; // Diferencia de luz entre los LDR

  Serial.print("LDR1: "); Serial.print(val1);
  Serial.print(" LDR2: "); Serial.print(val2);
  Serial.print(" Diff: "); Serial.println(diff);

  if (diff > 50 && pos < 180) { // Si LDR1 recibe más luz, girar a la derecha
    pos += 2;
  } 
  else if (diff < -50 && pos > 0) { // Si LDR2 recibe más luz, girar a la izquierda
    pos -= 2;
  }
  
  servo.write(pos); // Mover el servo a la nueva posición
  delay(300); // Esperar para evitar movimientos bruscos
}
