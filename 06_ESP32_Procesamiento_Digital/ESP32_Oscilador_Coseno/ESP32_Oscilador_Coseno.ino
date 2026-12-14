#define ADC0pin 36          // Pin del ADC0
#define DAC1pin 25          // Pin del DAC1
#define Tm 100             // ms

volatile int interruptCounter;
void IRAM_ATTR onTimer() {
  interruptCounter++;
}

hw_timer_t * timer = NULL;
void setup() {
  Serial.begin(115200);
  timer = timerBegin(0, 8000, true);
  timerAttachInterrupt(timer, &onTimer, true);
  timerAlarmWrite(timer, 10*Tm, true);
  timerAlarmEnable(timer);
}

const float b0=0, b1=0, b2=0; // Valores de la función de transferencia
const float a1=2.618033988749895, a2=-2.618033988749895 , a3=1;
float U = 0, U_1=0, U_2=0, U_3=0;          // Entrada del sistema y retrasos
float Y = 2.5, Y_1 = 2.309016994, Y_2 = 1.809016994, Y_3=1.190983006;          // Salida del sistema y retrasos
 
void loop() {
  if (interruptCounter > 0) { 
    interruptCounter--;
    U = analogRead(ADC0pin)*3.2/4095.0;           // lectura del ADC y pasar del rango [0;4095] al rango [0;3.2]
    Y = b0*U + b1*U_1 + b2*U_2 + a1*Y_1 + a2*Y_2 + a3*Y_3; // Ecuación de diferencia
    U_3 = U_2;
    U_2 = U_1;                                    // Guardar U(k-2) para el siguiente ciclo
    U_1 = U;                                      // Guardar U(k-1) para el siguiente ciclo
    Y_3 = Y_2;
    Y_2 = Y_1;                                    // Guardar Y(k-2) para el siguiente ciclo
    Y_1 = Y;                                      // Guardar Y(k-1) para el siguiente ciclo
    if (Y<0) Y=0;                                 // Límite inferior de la señal a 0v 
    if (Y>3.2) Y=3.2;                             // Límite superior de la señal a 3.2V 
    dacWrite(DAC1pin,Y*255/3.2);                  // convertir del rango [0;3.2] al rango [0;255] para escribir en el DAC
    Serial.print(U);
    Serial.print(",");
    Serial.println(Y);
  }
}
