const int pinvoltaje = 9;   // Pin digital para cargar el capacitor
const int pinVC = A0;       // Pin de lectura del voltaje en el capacitor

const float Vref = 5.0;     // Voltaje de referencia de Arduino
const int resolucion = 1023; // Resolución del ADC (10 bits)

void setup() {
    Serial.begin(9600);
    pinMode(pinvoltaje, OUTPUT);
    
    // Encabezado con tabulaciones (\t) para alinear las columnas
    Serial.println("Tiempo (s)\tVoltaje_Capacitor (V)");
}

void loop() {
    unsigned long t_inicio = millis(); // Tiempo inicial
    unsigned long t_actual = millis();

    while (t_actual - t_inicio < 2000) { // Ejecutar por 2 segundos
        digitalWrite(pinvoltaje, HIGH); // Activa el voltaje en el capacitor
        
        float VC = analogRead(pinVC) * (Vref / resolucion); // Lee el voltaje del capacitor
        float tiempo_seg = (millis() - t_inicio) / 1000.0; // Convertir a segundos

        Serial.print(tiempo_seg, 2); // Tiempo en segundos con 2 decimales
        Serial.print("\t"); // Tabulación
        Serial.println(VC, 3); // Voltaje en el capacitor con 3 decimales

        delay(10); // Esperar 50 ms antes de la siguiente medición
        t_actual = millis();
    }

    digitalWrite(pinvoltaje, LOW); // Apagar el voltaje después de 2 segundos
    while (true); // Detener el código
}
