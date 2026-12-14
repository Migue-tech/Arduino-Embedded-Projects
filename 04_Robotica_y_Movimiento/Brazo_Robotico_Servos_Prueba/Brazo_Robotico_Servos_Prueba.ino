#include <Servo.h>

// Crear objetos Servo
Servo servoBase;
Servo servoInferior1;
Servo servoInferior2;
Servo servoPinza;

void setup() {
  // Asociar los servos a pines
  servoBase.attach(3);       // Servo de rotación base
  servoInferior1.attach(5);  // Primer brazo inferior delante atras
  servoInferior2.attach(6);  // Segundo brazo inferior arrib abajo 
  servoPinza.attach(9);      // Pinza de agarre

  // Posiciones iniciales
  servoBase.write(90);        // Centro
  servoInferior1.write(90);   // Vertical
  servoInferior2.write(90);   // Vertical
  servoPinza.write(0);        // Pinza cerrada

  delay(1000); // Esperar un segundo al iniciar
}

void loop() {
  // Movimiento de ejemplo: secuencia básica

  // 1. Abrir pinza
  servoPinza.write(90); 
  delay(1000);
 
  //Inclinacion 
  servoInferior1.write(150); 
  delay(1000);
  //servoInferior1.write(90);
  //delay(1000);

  //Arriba Abajo
  servoInferior2.write(150); 
  delay(1000);
  
  servoPinza.write(0);
  delay(1000);
  
 servoInferior1.write(90);
  delay(1000);
  
  servoInferior2.write(100);
  delay(1000);
}
