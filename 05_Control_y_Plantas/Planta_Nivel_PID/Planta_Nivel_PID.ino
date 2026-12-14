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


//PID
float d, D = 13.0; //D es la distancia que hay del sensor a la base del tanque 14
float sk, Kp, Ti, Td, pk, pk_1, ek, ek_1, a, b, yk, qk, wk, uk, T;

int tm = 100;    // Tiempo de muestreo 
float lectura;
float tiempo_seg;
unsigned long t_inicio;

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
   
  sk = 3;    // Referencia
  Kp = 12;   // Proportional
  
  T = 1.0;     // Sample time
  Ti = 50.0;   // Integral
  Td = 7.5;    // Derivative        
  a = Kp*T/Ti;
  b = Kp*Td/T;
  pk = 0.0;
  pk_1 = 0.0;
  ek_1 = 0.0;

  t_inicio = millis();
  
}

void loop() {

  tiempo_seg = (millis() - t_inicio) / 1000.0; 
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

  d = distancia2; 
  yk = D - d;
  PID();

  Serial.print(tiempo_seg, 3); // Tiempo en segundos con 2 decimales
  Serial.print("\t");
  Serial.print(yk, 2);
  Serial.print("\t");
  Serial.print(ek, 2);
  Serial.print(" \t ");
  Serial.println(uk, 2);
  delay(100);

}

void PID()
{
  ek = sk - yk;
  pk = a*ek + pk_1;
  wk = Kp*ek;
  qk = b*(ek - ek_1);
  uk = wk + pk + qk;
  
 if(uk > 255.0)
    uk = 255;
  if(uk < 0)
    uk = 0;

  digitalWrite(IN3,LOW);  
  digitalWrite(IN4,HIGH);
  analogWrite(ENB, uk);

  pk_1 = pk;
  ek_1 = ek;
}


 
