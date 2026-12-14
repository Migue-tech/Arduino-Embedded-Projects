/*
Codigo desarrollado por: Miguel Angel Vargas
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>                
#include <DallasTemperature.h>

LiquidCrystal_I2C lcd(0x3F,16,2);
 
OneWire ourWire(2);                //Se establece el pin 2  como bus OneWire
 
DallasTemperature sensors(&ourWire); //Se declara una variable u objeto para nuestro sensor

int res = 10;
int vent = 9;

void setup() {
  
pinMode(res, OUTPUT);
pinMode(vent, OUTPUT);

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
  lcd.print("Control de Temp");
  lcd.setCursor(0,1);
  lcd.print("Temp:");
  lcd.print(temp);
  lcd.print(" *C");
  
  delay(400);
  lcd.clear();

  if(temp < 35){              
    digitalWrite(res, LOW);  
    digitalWrite(vent, HIGH);
 
  } else if(temp >= 35 && temp <= 45){ 
    digitalWrite(res, LOW);  
    digitalWrite(vent, LOW);  
  } else {         // Control de ventana para      
  
    digitalWrite(res, HIGH);  
    digitalWrite(vent, LOW);  
  }
}
