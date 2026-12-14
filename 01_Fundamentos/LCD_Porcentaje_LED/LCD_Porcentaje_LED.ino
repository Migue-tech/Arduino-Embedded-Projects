#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

int led = 6;
int pot = A0;

int valor;
int brillo;
float porcentaje;
float voltaje;

void setup() {
  Serial.begin(9600);
  
  pinMode(led, OUTPUT);
  pinMode(pot, INPUT);
  
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print("Logica de");
  lcd.setCursor(0,1);
  lcd.print("programacion");
  lcd.blink();
  delay(1200);
 
}

void loop() {
  
 lcd.noBlink();
 
 valor = analogRead(pot);
 brillo = map(valor, 0, 1023, 0, 255);
 analogWrite(led, brillo);
 delay(100);
 
 porcentaje = (brillo/255.0)*100.0;
 voltaje = (brillo/255.0)*5.0;

 lcd.setCursor(0,0);
 lcd.print("Brillo variable ");
 lcd.setCursor(0,1);
 lcd.print("Luz al: ");
 lcd.print(porcentaje);
 lcd.print("%");
 delay(5000);

 lcd.clear();
 lcd.setCursor(0,0);
 lcd.print("Voltaje: ");
 lcd.print(voltaje);
 lcd.print("V");
 delay(3000);
 
}
