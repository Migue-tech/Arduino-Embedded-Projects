#include <Servo.h>
#include <MPU6050.h>
#include <I2Cdev.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

//Definicion del brazo creando objetos Servo
Servo servoBase;
Servo servoInferior1;
Servo servoInferior2;
Servo servoPinza;

bool subiendo = true; // Al inicio la plataforma va hacia adelante

const int baseizq = 0;
const int baseder = 180;

const int inferior1UP = 30;
const int inferior1DO = 80;

const int inferior2UP = 80;
const int inferior2DO = 130;

const int pinzaOP = 0;
const int pinzaCL = 25;

//Infrarrojo
const int pinIR = 4;

//Definicion puente H
int izq = 10;
int der = A0;

//Definicion del ultrasonido 
int trig = 2;
int echo = 3;

//Variables auxiliares 
float deseada = 0;


void setup() {
  

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  Serial.print("Accelerometer range set to: ");
  switch (mpu.getAccelerometerRange()) {
  case MPU6050_RANGE_2_G:
    Serial.println("+-2G");
    break;
  case MPU6050_RANGE_4_G:
    Serial.println("+-4G");
    break;
  case MPU6050_RANGE_8_G:
    Serial.println("+-8G");
    break;
  case MPU6050_RANGE_16_G:
    Serial.println("+-16G");
    break;
  }
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  Serial.print("Gyro range set to: ");
  switch (mpu.getGyroRange()) {
  case MPU6050_RANGE_250_DEG:
    Serial.println("+- 250 deg/s");
    break;
  case MPU6050_RANGE_500_DEG:
    Serial.println("+- 500 deg/s");
    break;
  case MPU6050_RANGE_1000_DEG:
    Serial.println("+- 1000 deg/s");
    break;
  case MPU6050_RANGE_2000_DEG:
    Serial.println("+- 2000 deg/s");
    break;
  }
  
  // Asociar los servos a pines
  servoBase.attach(7);       // Servo de rotación base
  servoInferior1.attach(5);  // Primer brazo inferior delante atras
  servoInferior2.attach(6);  // Segundo brazo inferior arrib abajo 
  servoPinza.attach(9);      // Pinza de agarre

  // Posiciones iniciales
  servoBase.write(90);        // Centro
  servoInferior1.write(120);   // Vertical
  servoInferior2.write(100);   // Vertical
  servoPinza.write(35);        // Pinza cerrada
  
  pinMode(izq,OUTPUT);
  pinMode(der, OUTPUT);
  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
  pinMode(pinIR, INPUT);
  
  Serial.begin(9600);
  
  delay(500); // Esperar un segundo al iniciar
}

void loop() {

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  
  Serial.print("Rotation X: ");
  Serial.print(g.gyro.x);
  Serial.print(", Y: ");
  Serial.print(g.gyro.y);
  Serial.print(", Z: ");
  Serial.print(g.gyro.z);
  Serial.println(" rad/s");
  
   // Medición del IR
  int objetoDetectado = digitalRead(pinIR);

  if (objetoDetectado == 0) {
    digitalWrite(izq, LOW);
    digitalWrite(der, LOW);
    Serial.println("Objeto detectado por IR. Plataforma detenida.");
    delay(500);

   // Secuencia para tomar el objeto
      servoBase.write(0);
      delay(2000);
      servoInferior2.write(60);
      delay(2000);
      servoInferior1.write(165);
      delay(2000);
      servoPinza.write(90);
      delay(2000);
      
      //Devuelta
      servoInferior2.write(100);
      delay(2000);
      servoInferior1.write(120);
      delay(2000);
      servoBase.write(90);
      delay(2000);
      servoPinza.write(45);
      delay(2000);
      Serial.println("Objeto tomado.");

      //Depositar
      // Medir distancia
  
  }

 
  // Medir distancia
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long tiempo = pulseIn(echo, HIGH);
  float distancia = (tiempo / 58.2)-11;

  Serial.print("Distancia actual: ");
  Serial.print(distancia);
  Serial.println(" cm");

  float tolerancia = 1.0;

   if (subiendo) {
    // Avanzar hasta que alcance 30 cm
    if (distancia < 23 - tolerancia) {
      digitalWrite(izq, LOW);
      digitalWrite(der, HIGH);
    } else {
      digitalWrite(izq, LOW);
      digitalWrite(der, LOW);
      Serial.println("¡Límite superior alcanzado! Ahora retrocediendo...");
      subiendo = false; // Cambiar dirección
      delay(1000);
    }
  } else {
    // Retroceder hasta que vuelva a 0 cm
    if (distancia > 2 + tolerancia) {
      digitalWrite(izq, HIGH);
      digitalWrite(der, LOW);
    } else {
      digitalWrite(izq, LOW);
      digitalWrite(der, LOW);
      Serial.println("¡Regresó a 0 cm!");
      subiendo = true; // Descomenta si quieres que vuelva a comenzar
      delay(1000);     // Espera antes de comenzar de nuevo
    }
  }
  delay(1000);
  Serial.println("--------------------------------------------");
}
