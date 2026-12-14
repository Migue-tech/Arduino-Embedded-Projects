//Codigo para hacer la toma de datos del motor posicion

// Versión mínima - Solo envía posición
const int encoderA = 2;

volatile long encoderCount = 0;
volatile int lastState = 0;

void setup() {
  Serial.begin(57600);
  
  pinMode(encoderA, INPUT_PULLUP);
  lastState = digitalRead(encoderA);
  
  attachInterrupt(digitalPinToInterrupt(encoderA), countPulse, CHANGE);
}

void loop() {
  // Enviar solo el contador cada 50ms
  Serial.println(encoderCount);
  delay(50);
}

void countPulse() {
  int currentState = digitalRead(encoderA);
  if (currentState != lastState) {
    encoderCount++;
    lastState = currentState;
  }
}
