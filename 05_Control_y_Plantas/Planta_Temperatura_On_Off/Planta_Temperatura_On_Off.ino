#include <Wire.h>
#include <OneWire.h>                
#include <DallasTemperature.h>

// DS18b20
OneWire ourWire(2);                //Se establece el pin 2  como bus OneWire
DallasTemperature sensors(&ourWire); //Se declara una variable u objeto para nuestro sensor

int vent = 9;
int res = 10;

float tiempo_seg;
unsigned long t_inicio;

void setup() {

  pinMode(vent, OUTPUT);
  pinMode(res, OUTPUT);
  
  Wire.begin();

  delay(1000);
  Serial.begin(9600);

  Serial.println("Planta de control de Temperatura");

  sensors.begin();    //Se inicia el sensor ds18b20 
  t_inicio = millis();

}

void loop() {
  
  sensors.requestTemperatures();   //Se envía el comando para leer la temperatura
  float temp= sensors.getTempCByIndex(0); //Se obtiene la temperatura en ºC

  tiempo_seg = (millis() - t_inicio) / 1000.0;  // Convertir a segundos
  
  Serial.print(tiempo_seg, 3); 
  //Serial.print("s");
  Serial.print("\t"); // Tabulación
  Serial.println(temp); 
  //Serial.println("°C");

  delay(50);

 if (temp < 34.9) {              
    digitalWrite(res, LOW);     // LOW prende y HIGH prende
    digitalWrite(vent, HIGH);
  
  } else if (temp >= 34.9 && temp <= 36) { // Se busca una temperatura de 35
    digitalWrite(res, LOW);  
    digitalWrite(vent, LOW);  
  } else {         
    digitalWrite(res, HIGH);  
    digitalWrite(vent, LOW);  
  }
  
}
