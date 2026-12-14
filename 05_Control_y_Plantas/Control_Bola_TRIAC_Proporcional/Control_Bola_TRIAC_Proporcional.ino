#include <TimerOne.h>  // Librería para control de temporizador

// Pines del TRIAC y sensor ultrasónico
int Triac = 3;
#define trigPin 5
#define echoPin 6

// Variables para el control de fase
volatile int i = 0;
volatile boolean cruce_cero = false;
int dim = 30;  // Valor inicial del ángulo de disparo (0 = máxima potencia)
int T_int = 100;

// Variables del sensor ultrasónico
long duracion;
int altura_actual;

// Controlador
int altura_deseada = 70;  // Altura objetivo en cm
float kp = 2.0;           // Ganancia proporcional
int offset = 66;          // Potencia mínima (evita que la bola caiga)

void setup() {
  Serial.begin(9600);
  pinMode(Triac, OUTPUT);

  // Configuración del sensor ultrasónico
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Interrupciones
  attachInterrupt(0, deteccion_Cruce_cero, RISING);
  Timer1.initialize(T_int);
  Timer1.attachInterrupt(Dimer, T_int);
}

void deteccion_Cruce_cero() {
  cruce_cero = true;
  i = 0;
  digitalWrite(Triac, LOW);
}

void Dimer() {
  if (cruce_cero) {
    if (i >= dim) {
      digitalWrite(Triac, HIGH);
      i = 0;
      cruce_cero = false;
    } else {
      i++;
    }
  }
}

// Leer distancia desde el sensor ultrasónico
void leerUltrasonico() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duracion = pulseIn(echoPin, HIGH, 25000);  // timeout de 25 ms
  altura_actual = 100- duracion * 0.034 / 2;      // Convertir a cm
}

void loop() {
  leerUltrasonico();

  // Control proporcional simple
  int error = altura_deseada - altura_actual;
  dim = constrain(offset + kp * error, 50, 79);

//   Puedes descomentar esto para ver el comportamiento por serial
   Serial.print("Altura: "); Serial.print(altura_actual);
   Serial.print(" | Error: "); Serial.print(error);
   Serial.print(" | dim: "); Serial.println(dim);

  delay(50);  // Pequeño retardo para estabilidad
}
