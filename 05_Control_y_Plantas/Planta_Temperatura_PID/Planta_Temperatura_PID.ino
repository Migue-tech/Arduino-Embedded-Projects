
int vent = 9;
int res = 10;
int ENA = 11;
int IN1 = 5;
int IN2 = 6;

//Medicion temeratura
float templm;
const int lm = A0;

//Tiempos
float tiempo_seg;
unsigned long t_inicio;
unsigned long lastTime;
double deltaT = 0.2;

//Definiciones Controlador
float errSum, lastErr;
float error;
float ref = 35;  // Temperatura deseada
float kp = 0.9; 
float ki = 1; 
float kd = 0.5; 
float control; // señal de control u(t)
int pwm;


void setup() {

  pinMode(vent, OUTPUT);
  pinMode(res, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  delay(800);
  Serial.begin(9600);

  Serial.println("Planta de control de Temperatura");

  t_inicio = millis();

}

void loop() {
  
  unsigned long jetzt = millis();
   
  int x = analogRead(lm); 
  templm = (x * 500.0)/1024.0;

  tiempo_seg = (millis() - t_inicio) / 1000.0;  // Convertir a segundos
  
  //Serial.print(tiempo_seg, 3); 
  Serial.print("\t"); // Tabulación
  Serial.print(templm); 

  delay(200);
  
   error = ref - templm;
   errSum += (error * deltaT); //
   double dErr = (error - lastErr) / deltaT;
  control = kp * error + ki * errSum + kd * dErr;
  
  lastErr = error;
  lastTime = jetzt;
   
  pwm = map(control,-10,10,255,50);  // Escalamiento o mapeo para convertir la señal de control en PWM (0 a 255);

    if (pwm >= 255) pwm = 255;      //Limitador del control
    else if (pwm <= 50) pwm = 50 ;
 
    analogWrite(ENA, pwm); 
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    
  Serial.print("\t"); // Tabulación
  Serial.println(error); 

 // Serial.print("\t"); // Tabulación
  //Serial.println(pwm); 
  //Serial.print("\t"); // Tabulación
  //Serial.println(control); 
  
}
