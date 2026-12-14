/*
Codigo desarrollado por: Miguel Angel Vargas, Juan Sebastian Parto y Kevin David Galvanizado
*/

#include <Wire.h>
#include <OneWire.h>                
#include <DallasTemperature.h>

#include "DHT.h"

#define DHTPIN 5

// DS18b20
OneWire ourWire(2);                //Se establece el pin 2  como bus OneWire
DallasTemperature sensors(&ourWire); //Se declara una variable u objeto para nuestro sensor

//LM35
float templm;
float lecturalm;

//PT100
int to = 22;
float tempPt;
float lecturapt;

//DTH11
#define DHTTYPE DHT11 
float tempdt;
DHT dht(DHTPIN, DHTTYPE);

// Adquisicion de datos
const int daqlm = A0;       // Pin de lectura del voltaje 
const int daqpt = A1;       // Pin de lectura del voltaje 
int tm = 500;    // Tiempo de muestreo 

void setup() {
  
Wire.begin();

delay(1000);
Serial.begin(9600);

Serial.println("VoltajeLm(V) \t Tempt_Lm(°C) \t VoltajePt(V) \t Tempt_Pt(°C) \t Tempt_Dht(°C) \t Tempt_Ds(°C) ");

sensors.begin();    //Se inicia el sensor ds18b20
dht.begin();        // Se inicia el sensor Dht11

}

void loop() {

// DS18B20
  sensors.requestTemperatures();   //Se envía el comando para leer la temperatura
  float temp= sensors.getTempCByIndex(0); //Se obtiene la temperatura en ºC
  
// LM35
templm = analogRead(daqlm)/4.3; //Se divide por la ganancia para el ajuste de la formula
templm = (templm*500.0)/1024.0;

// DHT11
tempdt = dht.readTemperature();

// Adquisicion de Voltaje Lm
lecturalm = analogRead(daqlm) * (5.0 / 1023.0);   

// Adquisicion de datos Pt
lecturapt = ( analogRead(daqpt) * (5.0 / 1023.0) ); 
//tempPt = (to * 3.4)/ lecturapt;

tempPt = 59.59*lecturapt - 20.09;

//tempPt = 0.3468*lecturapt + 101.29;
//tempPt = 32.87 * lecturapt - 82.727;
//tempPt = (173.68 * lecturapt - 532.09)/ 0.3468;


// Visualizacion de datos
// VoltajeLm(V) \t Tempt_Lm(°C) \t VoltajePt(V) \t Tempt_Pt(°C) \t Tempt_Dht(°C) \t Tempt_Ds(°C)

//Lm
  Serial.print(lecturalm, 3);    // Voltaje con 3 decimales
  Serial.print("\t\t"); 
  Serial.print(templm, 4);
  Serial.print("°C");
  Serial.print("\t"); 

//Pt
  Serial.print(lecturapt,3);     // Voltaje con 3 decimales
  Serial.print("\t\t"); 
  Serial.print(tempPt, 4); 
  Serial.print("°C");
  Serial.print("\t");

//Dht
  Serial.print(tempdt, 4); 
  Serial.print("°C");
  Serial.print("\t");

//Ds
  Serial.print(temp, 4); 
  Serial.println("°C");

  delay(tm);                      // Tiempo de muestreo 

}
