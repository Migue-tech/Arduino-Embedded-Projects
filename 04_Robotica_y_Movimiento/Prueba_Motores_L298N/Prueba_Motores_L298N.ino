 int IN1 = 5;
int IN2 = 6;
int IN3 = 7;
int IN4 = 8;
int ENA = 10;
int ENB = 9;


void setup() {

 pinMode(IN1, OUTPUT);
 pinMode(IN2, OUTPUT);
 pinMode(IN3, OUTPUT);
 pinMode(IN4, OUTPUT);
 pinMode(ENA, OUTPUT);
 pinMode(ENB, OUTPUT);

}

void loop() {

  adelante();
  delay(300000);


}

//Definicion y creacion de funciones para el movimiento
void adelante(){
  analogWrite(ENA,255);
  analogWrite(ENB,255);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);   //MOTOR Der
  digitalWrite(IN3, HIGH);  //MOTOR Izq
  digitalWrite(IN4, LOW);

}
