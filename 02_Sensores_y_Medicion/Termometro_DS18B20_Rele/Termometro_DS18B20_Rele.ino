#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include <OneWire.h>                
#include <DallasTemperature.h>

LiquidCrystal_I2C lcd(0x27,16,2);
 
OneWire ourWire(2);                //Se establece el pin 2  como bus OneWire
 
DallasTemperature sensors(&ourWire); //Se declara una variable u objeto para nuestro sensor

int rele = 10;
int temp;
int maxim;


void setup() {
  pinMode(rele, OUTPUT);
  Wire.begin();

lcd.init();
lcd.backlight();
lcd.clear();

delay(1000);
Serial.begin(9600);
sensors.begin();   //Se inicia el sensor
}

void loop() {
  
sensors.requestTemperatures();   //Se envía el comando para leer la temperatura
float temp= sensors.getTempCByIndex(0); //Se obtiene la temperatura en ºC

Serial.print("Temperatura= ");
Serial.print(temp);
Serial.println(" C");
delay(500);       

lcd.setCursor(0,0);
lcd.print("Termometro Migue");
lcd.setCursor(0,1);
lcd.print("Temp:");
lcd.print(temp);
lcd.print(" *C");

delay(900);
lcd.clear();

if (temp >= 30.00){
  digitalWrite(rele, LOW);
}else{
  digitalWrite(rele, HIGH);
}
}
