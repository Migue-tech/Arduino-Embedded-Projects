 // Pines de conexión para el L298N
const int ENA = 9;   // Pin PWM para control de velocidad motor A
const int IN3 = 8;   // Pin de dirección 1 motor A
const int IN4 = 7;   // Pin de dirección 2 motor A

void setup() {

  pinMode(ENA, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  
  randomSeed(analogRead(0));
}

void loop() {

  int velocidadAleatoria = random(0, 255);
  
  analogWrite(ENA, velocidadAleatoria);
  
  
  // Esperar tiempo aleatorio entre 1 y 5 segundos
  int tiempoEspera = random(1000, 5001);
  delay(tiempoEspera);
}
