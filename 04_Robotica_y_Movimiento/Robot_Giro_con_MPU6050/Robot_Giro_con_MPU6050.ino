#include <Wire.h>
#include <MPU6050.h>

int IN1 = 9;
int IN2 = 8;
int IN3 = 7;
int IN4 = 6;
int ENA = 10;
int ENB = 11;

MPU6050 mpu;


void setup() {
   Serial.begin(9600);
   
   Wire.begin();
   mpu.initialize();
   
 pinMode(IN1, OUTPUT);
 pinMode(IN2, OUTPUT);
 pinMode(IN3, OUTPUT);
 pinMode(IN4, OUTPUT);
 pinMode(ENA, OUTPUT);
 pinMode(ENB, OUTPUT);
}

void loop() {
  
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  
  float yaw = atan2(gx, sqrt(gy*gy + gz*gz));// * 180.0 / PI
  Serial.print("El angulo es:" );
  Serial.print(yaw);
  
   adelante();
   delay(5000); // tiempo para recorrer 50 cm
   detenerse();
   delay(100);

 
 if(yaw < PI/2 ) {
   giroder();
   delay(100); // ajustar el tiempo de giro según la velocidad del motor
  
  }else{
    detenerse();
   delay(1000);
  }
  
 
}





void adelante(){
  analogWrite(ENA,100);
  analogWrite(ENB,100);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);   //MOTOR Der
  digitalWrite(IN3, LOW);  //MOTOR Izq
  digitalWrite(IN4, HIGH);
  Serial.println(" Adelante");
}

void atraz(){
  analogWrite(ENA,100);
  analogWrite(ENB,100);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  Serial.println("Atraz");
}

void giroder(){
  analogWrite(ENA,100);
  analogWrite(ENB,100);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);  //motor der
  digitalWrite(IN3, LOW);   //motor izq
  digitalWrite(IN4, HIGH);
  Serial.println("Derecha");
}

 void giroizq(){
  analogWrite(ENA,100);
  analogWrite(ENB,100);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);    //motor der 
  digitalWrite(IN3, HIGH);     //motor izq
  digitalWrite(IN4, LOW);
  Serial.println("Izquierda");
}

void detenerse(){
  analogWrite(ENA,0);
  analogWrite(ENB,0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  Serial.println("detener");
}
