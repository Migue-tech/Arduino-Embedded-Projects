#include <Servo.h>

Servo myServo;

int sensorPin = A0;       // Pin analógico donde está conectado el sensor
int sensorValue = 0;      // Valor leído del ADC
float voltage = 0.0;      // Variable para almacenar el voltaje
float referenceVoltage = 5.0;  // Voltaje de referencia (5V en la mayoría de los Arduino)
int servoPin = 9;

void setup() {
  myServo.attach(servoPin);  // Conectar el servomotor al pin especificado
  Serial.begin(9600);        // Iniciar la comunicación serial para depuración
}

void loop() {
  // Leer el valor del sensor analógico
  sensorValue = analogRead(sensorPin);

  // Convertir la lectura de ADC en un valor de voltaje
  voltage = sensorValue * (referenceVoltage / 1023.0);

  // Mostrar el voltaje en el monitor serial
  Serial.print("Sensor Value (ADC): ");
  Serial.print(sensorValue);
  Serial.print(" - Voltage: ");
  Serial.print(voltage);
  Serial.println("V");

  // Verificar si el voltaje es menor a 1V
  if (voltage  > 2.0) {
    // Mover el servomotor por 5 segundos a 360 grados
    myServo.write(-180);  // Mover en sentido horario
    delay(900);         // Esperar 5 segundos

    // Detener el servomotor y esperar 30 segundos
    myServo.write(90);   // Detener el servomotor
    delay(1000);        // Esperar 30 segundos

    // Volver a la posición inicial
    myServo.write(180);    // Cambiar de dirección
    delay(880);         // Esperar otros 5 segundos para regresar

    // Detener el servomotor
    myServo.write(90);   // Detener el servomotor nuevamente
  }
  else {
    // Si el voltaje es mayor o igual a 1V, no hacer nada
    Serial.println("Voltaje mayor o igual a 1V, no se mueve el servo.");
        myServo.write(90);
  }

  delay(1000);  // Esperar 1 segundo antes de la próxima lectura

}
