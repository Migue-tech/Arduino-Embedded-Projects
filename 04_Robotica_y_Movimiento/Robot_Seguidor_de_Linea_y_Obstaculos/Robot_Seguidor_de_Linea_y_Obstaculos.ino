/*
  *Codigo desarrollado por: Miguel Angel Vargas
 */
 
int IN1 = 9;
int IN2 = 8;
int IN3 = 7;
int IN4 = 6;
int ENA = 10;
int ENB = 11;

//Se declaran los sensores de infrarojo
int sensorizq = 4; //el izq
int sensorder = 5;
int valorizq;
int valorder;

const int trigger = 2;
const int echo = 3;

long distancia;
long tiempo;

int buzzer = 12;

void setup() {
   Serial.begin(9600);
 pinMode(IN1, OUTPUT);
 pinMode(IN2, OUTPUT);
 pinMode(IN3, OUTPUT);
 pinMode(IN4, OUTPUT);
 pinMode(ENA, OUTPUT);
 pinMode(ENB, OUTPUT);

 pinMode(sensorizq, INPUT);
 pinMode(sensorder, INPUT);
 
 pinMode(trigger, OUTPUT);
 pinMode(echo, INPUT);

 pinMode(buzzer, OUTPUT);

}

void loop() {

//INICIO PUNTO 1
/*
  digitalWrite(trigger, LOW);
  delayMicroseconds(5);
                                                       
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);   
         
  tiempo = pulseIn(echo, HIGH); 
  distancia = long (0.017*tiempo); 
  delay(100);           
  
 valorizq = digitalRead(sensorizq);
 valorder = digitalRead(sensorder);
 
 if(valorizq == 1 && valorder == 0){   //Segmento Seguidor de linea
  detenerse();
  delay(500);
  giroizq();
}
 else if(valorizq == 0 && valorder == 1){
  detenerse();
  delay(500);
  giroder();
}
else if(valorizq == 0 && valorder == 0){
  adelante();
 }

if(distancia <= 6){    //segmento de obstaculos
  detenerse();
  delay(200);
  
  giroder();
  delay(900);
  detenerse();
  delay(200);
  
  adelante();
  delay(600);
  detenerse();
  delay(200);
  
  giroizq();
  delay(900);
  detenerse();
  delay(200);
  
  adelante();
  delay(600);
  detenerse();
  delay(200);
  
  giroizq();
  delay(800);
  detenerse();
  delay(200);
  
  adelante();
  delay(300);
  
  detenerse();
  delay(500);
  giroder();
  delay(500);
} 
}
*/
//INICIO PUNTO 2
/*
digitalWrite(trigger, LOW);
  delayMicroseconds(5);
                                                        
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);   
         
  tiempo = pulseIn(echo, HIGH); 
  distancia = long (0.017*tiempo);       

valorizq = digitalRead(sensorizq);
valorder = digitalRead(sensorder);
  
  if(distancia <= 3){
    detenerse();
    delay(400);
    
    digitalWrite(buzzer, HIGH);
    delay(50);
    digitalWrite(buzzer, LOW);
    delay(50);
    digitalWrite(buzzer, HIGH);
    delay(50);
    digitalWrite(buzzer, LOW);
    delay(50);
    
    atraz();
    delay(600);
    giroder();
    delay(1000); 
}

  if(valorizq == 1 && valorder == 1){
    detenerse();
    delay(200);
    atraz();
    delay(300);
    detenerse();
    delay(200);
    giroder();
    delay(900);   
     }

  else if(valorizq == 0 && valorder == 1){
    detenerse();
    delay(200);
    giroizq();
    delay(900);
  }

  else if(valorizq == 1 && valorder == 0){
    detenerse();
    delay(200);
    giroder();
    delay(900);
}
  adelante();
}
*/
//INICIO PUNTO 3
  digitalWrite(trigger, LOW);
  delayMicroseconds(5);
                                                        
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
            
  tiempo = pulseIn(echo, HIGH); 
  distancia = long (0.017*tiempo);            
  delay(50);

 valorizq = digitalRead(sensorizq);
 valorder = digitalRead(sensorder);
 
if(distancia <= 10){
    if(!valorizq == 0 && !valorder == 0){
      detenerse();
      delay(200);
    atraz();
    delay(300);
    giroder();
    delay(600);
    }
  }
  
 if(valorizq == 1 && valorder == 1){
    detenerse();
    delay(200);
    atraz();
    delay(300);
    detenerse();
    delay(200);
    giroder();
    delay(900);
     }

  else if(valorizq == 0 && valorder == 1){
    detenerse();
    delay(200);
    giroizq();
    delay(900);
  }

  else if(valorizq == 1 && valorder == 0){
    detenerse();
    delay(200);
    giroder();
    delay(900);
   }  
  adelante();
}
 
void adelante(){
  analogWrite(ENA,70);
  analogWrite(ENB,70);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);   //MOTOR Der
  digitalWrite(IN3, LOW);  //MOTOR Izq
  digitalWrite(IN4, HIGH);
  Serial.println(" Adelante");
}

void atraz(){
  analogWrite(ENA,70);
  analogWrite(ENB,70);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  Serial.println("Atraz");
}

void giroder(){
  analogWrite(ENA,0);
  analogWrite(ENB,70);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);  //motor der
  digitalWrite(IN3, LOW);   //motor izq
  digitalWrite(IN4, HIGH);
  Serial.println("Derecha");
}

 void giroizq(){
  analogWrite(ENA,70);
  analogWrite(ENB,0);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);    //motor der 
  digitalWrite(IN3, LOW);     //motor izq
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
