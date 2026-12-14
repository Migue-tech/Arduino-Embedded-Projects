#include <DHT.h>

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

int sensor = 2;
int ventilador = 10;
int temp;

DHT dht (sensor, DHT11);

void setup() {
  Wire.begin();

  lcd.init();
  lcd.backlight();
  lcd.clear();

  delay(1000);
  Serial.begin(9600);
  dht.begin();
  pinMode(ventilador, OUTPUT);
}

void loop() {

 temp = dht.readTemperature();
 Serial.print("Temperatura: ");
 Serial.print(temp);

 lcd.setCursor(0,0);
 lcd.print("Termometro Migue");
 lcd.setCursor(0,1);
 lcd.print("Temp:");
 lcd.print(temp);
 lcd.print(" *C");
 
 delay(1000);
 lcd.clear();
 
 if (temp >= 30) { 
 
 digitalWrite (ventilador, LOW);
 
   }
 }
    
