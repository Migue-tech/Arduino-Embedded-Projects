 /*
  *Codigo desarrollado por: Miguel Angel Vargas
 */
int IN1 = 5;
int IN2 = 6;
int IN3 = 7;
int IN4 = 8;
int ENA = 10;
int ENB = 11;

int polvo = 4;
int detectpolvo; //variable donde guardo los datos del sensor
int rele = 9;

int pin_led = 13;


volatile unsigned long aleatorio;


int sensorder = 2;
int sensorizq = 3;
volatile bool sensorderdetect = false; 
volatile bool sensorizqdetect = false;
unsigned long tiempo_robot_giro;
volatile unsigned long last_change;


void setup() {
  
  Serial.begin(9600);
 pinMode(IN1, OUTPUT);
 pinMode(IN2, OUTPUT);
 pinMode(IN3, OUTPUT);
 pinMode(IN4, OUTPUT);
 pinMode(ENA, OUTPUT);
 pinMode(ENB, OUTPUT);

 pinMode(polvo, INPUT);
 pinMode(rele, OUTPUT);
 pinMode(pin_led, OUTPUT);

randomSeed(analogRead(A0));


 attachInterrupt (digitalPinToInterrupt(sensorder), sensorderecho, FALLING); 
 attachInterrupt (digitalPinToInterrupt(sensorizq), sensorizquierdo, FALLING); 
 pinMode(sensorder, INPUT_PULLUP);
 pinMode(sensorizq, INPUT_PULLUP);
}

void loop() {

 
 // inicio funcion random
  
  /*
 if(aleatorio < 4){
  giroizq();
  delay(1000);
  adelante ();
 }
 
if(aleatorio > 4 && aleatorio < 8){

  adelante ();
 }

if(aleatorio > 8){
  giroder();
  delay(1000);
  adelante ();
 }
*/

 //Deteccion de polvo

detectpolvo = digitalRead(polvo);
if (detectpolvo == HIGH){
  Serial.print("Polvo detectado");
  //adelante ();
  digitalWrite(rele, LOW);  
  delay(1000);
 }
 else{
  digitalWrite(rele,HIGH);
 }


//Deteccion de obstaculos
 
    if (sensorderdetect == true) {
     if(( millis() - tiempo_robot_giro) > (aleatorio * 1000)) {
       sensorderdetect = false;
     }

     return;
   }

   if(sensorizqdetect == true) {
     if (( millis() - tiempo_robot_giro) > (aleatorio * 1000)) {
       sensorizqdetect = false;
     }

     return;
   }


  if(sensorderdetect == false && sensorizqdetect == false){
    adelante();
  }



}

//Definicion y creacion de funciones para el movimiento
void adelante(){
  analogWrite(ENA,100);
  analogWrite(ENB,100);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);   //MOTOR Der
  digitalWrite(IN3, HIGH);  //MOTOR Izq
  digitalWrite(IN4, LOW);
  Serial.println(" Adelante");
}

void atraz(){
  analogWrite(ENA,100);
  analogWrite(ENB,100);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  Serial.println("Atraz");
}

void giroder(){
  analogWrite(ENA,128);
  analogWrite(ENB,128);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);  //motor der
  digitalWrite(IN3, HIGH);   //motor izq
  digitalWrite(IN4, LOW);
  Serial.println("Derecha");
}

 void giroizq(){
  analogWrite(ENA,128);
  analogWrite(ENB,128);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);    //motor der 
  digitalWrite(IN3, LOW);     //motor izq
  digitalWrite(IN4, HIGH);
  Serial.println("Izquierda");
}

void detener(){
  analogWrite(ENA,0);
  analogWrite(ENB,0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  Serial.println("detener");
}

 //Creacion de funciones de los sensores de choque sin glitch
 
void sensorderecho(){
  
  unsigned long tiempo_actual = millis();
  unsigned long duracion = tiempo_actual - last_change;
  last_change = tiempo_actual;

  if(duracion < 500){
    return;
  }
  
  if(sensorizqdetect == true){
    return;
  }

  digitalWrite(pin_led, !digitalRead(pin_led)); //Para identificar visualmente si se ingresa a la funcion del sensor derecho
  atraz();// retrocede un poco antes de girar
  delay(1000);
   Serial.print("choque giro izq");
 
  sensorderdetect = true;
  tiempo_robot_giro = millis();
  aleatorio = random(1,6);
  giroizq();
}

void sensorizquierdo(){

  unsigned long tiempo_actual = millis();
  unsigned long duracion = tiempo_actual - last_change;
  last_change = tiempo_actual;

  if(duracion < 500){
    return;
  }
  
  if(sensorderdetect == true){
    return;
  }

  digitalWrite(pin_led, !digitalRead(pin_led)); //Para identificar visualmente si se ingresa a la funcion del sensor izquierdo
 
  atraz();// retrocede un poco antes de girar
  delay(1000);
  
  
  Serial.print("choque giro der");

   
  sensorizqdetect = true;
  tiempo_robot_giro = millis();
  aleatorio = random(1,6);
  giroder();
}
