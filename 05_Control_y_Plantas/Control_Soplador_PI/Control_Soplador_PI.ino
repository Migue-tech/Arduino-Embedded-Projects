#include <TimerOne.h>
#define TRIG_PIN 7
#define ECHO_PIN 6
#define TRIAC_PIN 3

// Parámetros PI y setpoint
float setpoint = 30.0;
float Kp = 20.0;    // empieza con Kp grande
float Ki = 0.8;     // integral a 0 al inicio
float errorSum = 0;

// Variables de temporización
unsigned long lastTime = 0;
const unsigned long sampleTime = 50;

// Variables dimmer
volatile int i = 0;
volatile bool cruce_cero = false;
int dim = 30;
const int T_int = 100;

// Medición
float distancia;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(TRIAC_PIN, OUTPUT);

  attachInterrupt(0, deteccion_Cruce_cero, RISING);
  Timer1.initialize(T_int);
  Timer1.attachInterrupt(Dimer);
}

void loop() {
  unsigned long now = millis();
  if (now - lastTime >= sampleTime) {
    lastTime = now;

    // 1) Mide distancia
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    long dur = pulseIn(ECHO_PIN, HIGH, 30000);
    distancia = (dur==0) ? 999 : dur * 0.034 / 2.0;

    // 2) Calcula PI
    float error = setpoint - distancia;
    errorSum += error;
    float control = - Kp * error + Ki * errorSum;//u +para accion directa

    // 3) Mapear control a dim
    control = constrain(control, -20, 20);
    dim = map(control, -20, 20, 83, 50);
    dim = constrain(dim, 50, 83);

    // 4) Debug completo
    Serial.print("dist:"); Serial.print(distancia);
    Serial.print("  err:"); Serial.print(error);
    Serial.print("  sum:"); Serial.print(errorSum);
    Serial.print("  ctrl:"); Serial.print(control);
    Serial.print("  dim:"); Serial.println(dim);
  }
}

void deteccion_Cruce_cero() {
  cruce_cero = true; i = 0; digitalWrite(TRIAC_PIN, LOW);
}
void Dimer() {
  if (cruce_cero) {
    if (i >= dim) {
      digitalWrite(TRIAC_PIN, HIGH);
      cruce_cero = false; i = 0;
    } else i++;
  }
}
