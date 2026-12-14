/*
  *Codigo desarrollado por: Miguel Angel Vargas
 */


int IN1 = 9;
int IN2 = 8;
int IN3 = 7;
int IN4 = 6;
int ENA = 10;
int ENB = 11;



 
void setup() {
   Serial.begin(9600);
 pinMode(IN1, OUTPUT);
 pinMode(IN2, OUTPUT);
 pinMode(IN3, OUTPUT);
 pinMode(IN4, OUTPUT);
 pinMode(ENA, OUTPUT);
 pinMode(ENB, OUTPUT);

}

void loop() {


   /*
  //punto 1
adelante();
delay(1300); //1950 so close
detenerse();
delay(6000);
 */

  /*
 //punto 2
 adelante();
 delay(800);
 
 giroder();
 delay(350);
 
 detenerse();
 delay(500);

 adelante();
 delay(700);

 detenerse();
 delay(6000);
*/
 //punto 3
 /*
 adelante();
 delay(1300);
 
 detenerse(),
 delay(500);
 
 giroder();
 delay(550);
 
 detenerse(),
 delay(500);
 
 adelante();
 delay(1300);
 
 detenerse();
delay(6000);
*/
  /*
 //punto 4
 
 adelante();
 delay(800);
 
 detenerse(),
 delay(500);

 giroder();
 delay(400);
 
 detenerse(),
 delay(500);

 adelante();
 delay(800);
 
 detenerse(),
 delay(500);
 
 giroder();
 delay(400);

 detenerse(),
 delay(400);

 adelante();
 delay(800);

 detenerse(),
 delay(300);

giroder();
 delay(400);

 detenerse(),
 delay(6000);
 */
 //Punto 5
 
 
 adelante();
 delay(3000);

 giroder();
 delay(200);

  adelante();
 delay(1500);
 
 giroder();
 delay(200);

  adelante();
 delay(3000);
 
 giroder();
 delay(200);

 adelante();
 delay(1500);

 giroder();
 delay(500);
 

 
 
 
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
  Serial.println("Izquierda bobo hpta");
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
