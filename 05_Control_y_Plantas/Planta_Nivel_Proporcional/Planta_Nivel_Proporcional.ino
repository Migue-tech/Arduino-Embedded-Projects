
int IN3 = 7;
int IN4 = 8;
int ENB = 9;

int trigT1 = 2;
int echoT1 = 3;
int tiempo1;
float distancia1;

int trigT2 = 4;
int echoT2 = 5;
int tiempo2;
float distancia2;

float offsetS2 = 0.9;

float error;
int k = 2;  //primera prueba era 1
float control;

int ref = 7;

void setup() {
  Serial.begin(9600);
  pinMode(trigT1,OUTPUT);
  pinMode(echoT1,INPUT);

  pinMode(trigT2,OUTPUT);
  pinMode(echoT2,INPUT);
 
  //El positivo de la motobomba va en el OUT4 y el negativo en el OUT 3
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);  
  analogWrite(ENB, 0);  
  
}

void loop() {
  
  //digitalWrite(IN3,LOW);  
  //digitalWrite(IN4,HIGH);
  
// Lectura Sensor 1
  digitalWrite(trigT1, LOW);
  delayMicroseconds(2);
  digitalWrite(trigT1, HIGH);
  delayMicroseconds(10); // Pulso estándar de 10us
  digitalWrite(trigT1, LOW);
  tiempo1 = pulseIn(echoT1, HIGH);
  distancia1 = tiempo1 / 58.2;

  delay(60); // Aumentamos un poco el margen para evitar interferencia entre sensores

  // Lectura Sensor 2
  digitalWrite(trigT2, LOW);
  delayMicroseconds(2);
  digitalWrite(trigT2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigT2, LOW);
  tiempo2 = pulseIn(echoT2, HIGH);
  distancia2 = ( tiempo2 / 58.2 )- offsetS2;
  
  // Mostrar resultados
  Serial.print("S1: ");
  Serial.print(distancia1, 2);
  Serial.print(" cm \t S2: ");
  Serial.print(distancia2, 2);
  Serial.print(" cm");
  
  delay(100);

  error = ref - distancia2;
  Serial.print("\t e: ");
  Serial.println(error, 2);

  control = error * k;

  int sat = map(control, -7, 4, 255, 0);
  //int sat = map(control, 0, ref, 255, 0); //kanojo
  
  digitalWrite(IN3,LOW);  
  digitalWrite(IN4,HIGH);
  analogWrite(ENB, sat);
  

 /*if(distancia1 <= ){ //12, 10 y 8 cm 
    Serial.println("Código detenido.");
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);  
    while (true);    
  }*/
 
}
