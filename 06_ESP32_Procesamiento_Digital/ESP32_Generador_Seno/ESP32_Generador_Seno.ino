#define LED_BUILTIN 2
#define ADC1_7pin 35       // Pin del ADC1_7
#define DAC1pin 25         // Pin del DAC1
#define Tm 0.2             // ms
#define Frec  540         // Frecuencia de la señal a generar

volatile int interruptCounter=0;
void IRAM_ATTR onTimer() {
  interruptCounter++;
}

hw_timer_t * timer = NULL;
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  //Serial.begin(115200);
  timer = timerBegin(0, 8000, true);
  timerAttachInterrupt(timer, &onTimer, true);
  timerAlarmWrite(timer, 10*Tm, true);
  timerAlarmEnable(timer);
}

const double pi = 3.1415926535897932384626433832795;
double Y = 1;          // Salida del sistema y retrasos
long unsigned int k=0;

 
void loop() {
  if (interruptCounter > 0) { 
    interruptCounter--;
    if (interruptCounter>0)   digitalWrite(LED_BUILTIN, HIGH);  // turn the LED on (HIGH is the voltage level)
    Y = ((sin(2*pi*Tm/1000*Frec*k)+sin(2*pi*Tm/1000*150*k)+sin(2*pi*Tm/1000*210*k)+sin(2*pi*Tm/1000*300*k)+sin(2*pi*Tm/1000*600*k)+sin(2*pi*Tm/1000*725*k)+sin(2*pi*Tm/1000*1100*k)+sin(2*pi*Tm/1000*1200*k)+sin(2*pi*Tm/1000*1250*k))/9)+1.5;
    k++;
    if (Y<0) Y=0;                                 // Límite inferior de la señal a 0v 
    if (Y>3.2) Y=3.2;                             // Límite superior de la señal a 3.2V 
    dacWrite(DAC1pin,Y*255/3.2);                  // convertir del rango [0;3.2] al rango [0;255] para escribir en el DAC
    //Serial.println(Y);
  }
}
