//v2.0
const int daq = A0;       // Pin de lectura del voltaje 
int tiempo = 2000;       //Tiempo de la toma de datos
int tm = 10;    // Tiempo de muestreo 

int pulso=9;

float lectura;
float tiempo_seg;
unsigned long t_inicio;

void setup() {
    Serial.begin(9600);
    pinMode(pulso,OUTPUT);
    // Encabezado con tabulaciones (\t) para alinear las columnas
    Serial.println("Tiempo(s)\tVoltaje(V)");
    t_inicio = millis();
}

void loop() {
 digitalWrite(pulso,HIGH);
        lectura = analogRead(daq) * (5.0 / 1023.0);   
        tiempo_seg = (millis() - t_inicio) / 1000.0;  // Convertir a segundos

        Serial.print(tiempo_seg, 3); // Tiempo en segundos con 2 decimales
        Serial.print("\t"); // Tabulación
        Serial.println(lectura, 4); // Voltaje en el capacitor con 3 decimales

        delay(tm);                      // Tiempo de muestreo 

        if(millis()-t_inicio < tiempo){
          //Serial.println("Ejecutando código...");
    }else{
      digitalWrite(pulso,LOW);
      Serial.println("Código detenido.");
      
      while (true);                                //Detener el código
    }
}
