#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

 int pulsador = 2; // tiene un resistencia de 10k 
 
void setup() {
  lcd.init();
  lcd.backlight();
  lcd.clear();

  delay(1000);
  Serial.begin(9600);
 
  pinMode(13, OUTPUT);//resistencia de 330
  pinMode(pulsador, INPUT);
  
}
void loop() {
  
  if(digitalRead(pulsador) == LOW){
  digitalWrite(13, LOW); 
   lcd.setCursor(0,0);
  lcd.print("Led Apagado");
  delay(100);
  
  } else{
      digitalWrite(13, HIGH); 
      lcd.print("Led Encendido"); 
      delay(100);  
  } 

 lcd.clear();                     
}
