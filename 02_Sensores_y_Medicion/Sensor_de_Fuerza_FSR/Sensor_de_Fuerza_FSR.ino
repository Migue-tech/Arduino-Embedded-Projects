const int fsrPin = A0;  // Sensor de fuerza
const int numLEDs = 4;  // Número de LEDs
const int ledPins[] = {4, 5, 6};  // Pines de los LEDs

void setup() {
    for (int i = 0; i < numLEDs; i++) {
        pinMode(ledPins[i], OUTPUT);
        digitalWrite(ledPins[i], LOW);  // Asegurar que inician apagados
    }
    Serial.begin(9600);
}

void loop() {
    int fsrValue = analogRead(fsrPin); // Leer sensor
    int numLedsOn = map(fsrValue, 0, 1000, 0, numLEDs); // Mapear a cantidad de LEDs

    Serial.print("Fuerza: ");
    Serial.print(fsrValue);
    Serial.print(" - LEDs encendidos: ");
    Serial.println(numLedsOn);

    // Encender LEDs progresivamente
    for (int i = 0; i < numLEDs; i++) {
        if (i < numLedsOn) {
            digitalWrite(ledPins[i], HIGH); // Encender LED
        } else {
            digitalWrite(ledPins[i], LOW); // Apagar LED
        }
    }

    delay(50);
}
