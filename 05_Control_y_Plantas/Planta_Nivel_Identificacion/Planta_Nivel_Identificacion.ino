
int tiempo = 300000;       //Tiempo de la toma de datos
int tm = 100;    // Tiempo de muestreo 

int pulso=9;

float lectura;
float tiempo_seg;
unsigned long t_inicio;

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
    
  t_inicio = millis();
  
}

void loop() {
  
  digitalWrite(IN3,LOW);  
  digitalWrite(IN4,HIGH);
  analogWrite(ENB, 255);
   
  tiempo_seg = (millis() - t_inicio) / 1000.0; 

  Serial.print(tiempo_seg, 3); // Tiempo en segundos con 2 decimales
  Serial.print("\t");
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
  Serial.print(distancia1, 2);
  Serial.print("\t");
  Serial.println(distancia2, 2);
  
  delay(tm);
/*
  if(millis()-t_inicio < tiempo){
          //Serial.println("Ejecutando código...");
    }else{
      digitalWrite(pulso,LOW);
      Serial.println("Código detenido.");
      
      while (true);                                //Detener el código
    }
*/
}
