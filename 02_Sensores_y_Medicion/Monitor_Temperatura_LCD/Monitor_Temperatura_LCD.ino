
#include <LiquidCrystal_I2C.h>
#include "sensar.h"

LiquidCrystal_I2C lcd(0x27,20,4);

int sensortemp = A0;

float temp;
float tabla[5];

void setup() {

  Serial.begin(9600);  //Se inicial el monitor serial
  
  lcd.init();            //Se inicializa la pantalla lcd con el nombre del sistema
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,1);
  lcd.print("Sistema de monitoreo");
  lcd.setCursor(0,2);
  lcd.print("de Temperatura");
  delay(1500);
  
}

void loop() {

 lcd.clear();
 lcd.setCursor(0,0);
 lcd.print("Temperatura Actual");   
 lcd.setCursor(0,1);
 lcd.print("Temp:");
 sens();                                 //Uso de funcion en libreria
 lcd.print(temp);
 lcd.print(" *C");
 
 

 for (byte j = 0; j < 5; j = j + 1) {
 temp = analogRead(sensortemp);
 temp = (temp * 500.0) / 1024.0;          //Se guardan los valores de temperatura en el arreglo
 delay(50);
 tabla[j] = temp; 
}

 lcd.setCursor(0,2);

 
 for (byte i = 0; i < 5; i = i + 1) {
  Serial.print(tabla[i]);
  Serial.print(" | "); 
  if(i >= 3){
    lcd.setCursor(0,3);
  }                                      //Se imprimen los valores del arreglo en la tabla (lcd)
  lcd.print(tabla[i]);
  lcd.print("|");
}
 
 delay(1000);
 lcd.clear();
 }
