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

const float b=0.95; // Valores de la función de transferencia
const float a=0.90;
float U = 0, U_1=0;          // Entrada del sistema y retrasos
float Y = 0.172963253362141, Y_1 = -0.747231937653532;          // Salida del sistema y retrasos
 
void loop() {
  if (interruptCounter > 0) { 
    interruptCounter--;
    U = analogRead(ADC0pin)*3.2/4095.0;           // lectura del ADC y pasar del rango [0;4095] al rango [0;3.2]
    Y = b*U - b*U_1 + a*Y_1; // Ecuación de diferencia
                                       // Guardar U(k-2) para el siguiente ciclo
    U_1 = U;                                      // Guardar U(k-1) para el siguiente ciclo
                                     // Guardar Y(k-2) para el siguiente ciclo
    Y_1 = Y;                                      // Guardar Y(k-1) para el siguiente ciclo
    if (Y<0) Y=0;                                 // Límite inferior de la señal a 0v 
    if (Y>3.2) Y=3.2;                             // Límite superior de la señal a 3.2V 
    dacWrite(DAC1pin,Y*255/3.2);                  // convertir del rango [0;3.2] al rango [0;255] para escribir en el DAC
    Serial.print(U);
    Serial.print(",");
    Serial.println(Y);
  }
}
