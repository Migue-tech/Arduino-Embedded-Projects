
float daq;
float lectura;
unsigned long tiempoInicio;


void setup() {
  Serial.begin(9600);
  Serial.print("LABEL, hora, lectura");
  tiempoInicio = millis();
}

void loop() {
  daq = analogRead(A0);
  lectura = daq * (5.0 / 1023.0);  // Para 5V de referencia

  Serial.print("DATA,TIME,");
  Serial.println(lectura);
  delay(10);

 
  if (millis() - tiempoInicio < 2000) {
    //Serial.println("Ejecutando código...");
  } else {
    Serial.println("Código detenido.");
    while (true); // Bucle infinito para detener el código
  }
}
