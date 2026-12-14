#include <Servo.h>
#include <MPU6050.h>
#include <I2Cdev.h>
#include <Wire.h>

//Definicion del brazo creando objetos Servo
Servo servoBase;
Servo servoInferior1;
Servo servoInferior2;
Servo servoPinza;

const int baseizq = 0;
const int baseder = 180;

const int inferior1UP = 30;
const int inferior1DO = 80;

const int inferior2UP = 80;
const int inferior2DO = 130;

const int pinzaOP = 0;
const int pinzaCL = 25;

//Definicion puente H
int izq = 10;
int der = A0;

//Definicion del ultrasonido 
int trig = 2;
int echo = 3;

//Variables auxiliares 
float deseada = 0;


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
  
  pinMode(izq,OUTPUT);
  pinMode(der, OUTPUT);
  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
  
  Serial.begin(9600);
  
  delay(500); // Esperar un segundo al iniciar
}

void loop() {
  //Se lee el valor deseado del monitor serial
 if (Serial.available() > 0) {
    float nueva = Serial.parseFloat();
    if (nueva > 0) {
      deseada = nueva;
      Serial.print("Distancia deseada actualizada a: ");
      Serial.println(deseada);
    }
  }

  // Medir distancia
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long tiempo = pulseIn(echo, HIGH);
  float distancia = (tiempo / 58.2)-12;

  Serial.print("Distancia actual: ");
  Serial.println(distancia);

  if (deseada > 0) {
    float tolerancia = 1.0; // margen de 1 cm para evitar rebotes

    if (distancia > deseada + tolerancia) {
      // Está más lejos, avanzar hacia adelante
      digitalWrite(izq, HIGH);
      digitalWrite(der, LOW);
    } else if (distancia < deseada - tolerancia) {
      // Está muy cerca, retroceder
      digitalWrite(izq, LOW);
      digitalWrite(der, HIGH);
    } else {
      // Dentro del rango deseado, detener motor
      digitalWrite(izq, LOW);
      digitalWrite(der, LOW);
      Serial.println("¡Distancia alcanzada!");
    }
  }

  delay(10000); // Esperar en la posicion 
}
