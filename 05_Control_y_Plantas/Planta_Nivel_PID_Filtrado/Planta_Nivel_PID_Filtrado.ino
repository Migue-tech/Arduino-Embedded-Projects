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
int k = 2;
float control;
float error;

// PID
float d, D = 13.0;
float sk, Kp, Ki, Kd;
float yk, ek, lastErr, errSum, dErr;
float uk;
float x;
unsigned long lastTime, jetzt;
float deltaT;

// Filtro EMA para distancia2
float alpha = 0.1;
float distancia2Filt = 0;

void setup() {
  Serial.begin(9600);
  pinMode(trigT1, OUTPUT);
  pinMode(echoT1, INPUT);
  pinMode(trigT2, OUTPUT);
  pinMode(echoT2, INPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, 0);

  sk  = 5.0;
  Kp  = 9.3237;
  Ki  = 9.3237 / 40.0;
  Kd  = 9.3237 * 7.5;

  errSum  = 0.0;
  lastErr = 0.0;
  lastTime = millis();
}

void loop() {
  // Lectura Sensor 1
  digitalWrite(trigT1, LOW);
  delayMicroseconds(2);
  digitalWrite(trigT1, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigT1, LOW);
  tiempo1 = pulseIn(echoT1, HIGH);
  distancia1 = tiempo1 / 58.2;
  delay(60);

  // Lectura Sensor 2
  digitalWrite(trigT2, LOW);
  delayMicroseconds(2);
  digitalWrite(trigT2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigT2, LOW);
  tiempo2 = pulseIn(echoT2, HIGH);
  distancia2 = (tiempo2 / 58.2) - offsetS2;

  // Filtro EMA
  distancia2Filt = alpha * distancia2 + (1.0 - alpha) * distancia2Filt;

  d  = distancia2Filt;
  yk = D - d;
  PID();

  Serial.print(" cm \t S2: ");
  Serial.print(distancia2Filt, 2);
  Serial.print(" cm \t nivel: ");
  Serial.print(yk, 2);  
  Serial.print(" cm \t e: ");
  Serial.print(error, 2);
  Serial.print(" \t con: ");
  Serial.print(control, 2);
 
  Serial.print(" \t uk: ");
  Serial.println(uk, 2);


  delay(50);
}

void PID() {
  jetzt  = millis();
  deltaT = (jetzt - lastTime) / 1000.0;  // ms → segundos

  // Evitar deltaT=0 en la primera iteracion
  if (deltaT <= 0.0) deltaT = 0.001;

  error = sk - yk;

  errSum += (error * deltaT);
  dErr    = (error - lastErr) / deltaT;
  control = Kp * error + Ki * errSum + Kd * dErr;

  lastErr  = error;
  lastTime = jetzt;

  // Anti-windup: limitar la acumulacion integral
  if (errSum >  255.0 / Ki) errSum =  255.0 / Ki;
  if (errSum < -255.0 / Ki) errSum = -255.0 / Ki;

  uk = map(control, 240, 50, 0, 250);
  if (uk >= 255) uk = 255;
  if (uk <= 50)  uk = 50;

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, (int)uk);
}
