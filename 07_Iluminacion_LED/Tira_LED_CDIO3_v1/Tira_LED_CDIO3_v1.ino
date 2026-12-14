#include <Adafruit_NeoPixel.h>
#include <avr/power.h>

#define PIN 6

#define NUMPIXELS      8

Adafruit_NeoPixel pixels = Adafruit_NeoPixel(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

void setup() {

  pixels.begin();
  Serial.begin(9600);
  

}

void loop() {
  
  int delayval = 50;
  
  uint32_t amarillo = pixels.Color(150, 150, 0);
  uint32_t rojopast = pixels.Color(236, 64, 122);
  uint32_t celeste = pixels.Color(0, 150, 150);
  uint32_t azul = pixels.Color(0, 0, 150);
  uint32_t morado = pixels.Color(150, 0, 150);
  uint32_t blanco = pixels.Color(150, 150, 150);

  uint32_t prueba = pixels.Color(150, 0, 150);

  if(Serial.available()>0){
    char valor=Serial.read();

    switch(valor){
      case 'r':  pixels.fill(rojopast);
      pixels.show();   
      break;

      case 'c':pixels.fill(celeste);
      pixels.show();
      break;

      case 'b':  pixels.fill(blanco);
      pixels.show();   
      break;

      case 'a':pixels.fill(amarillo);
      pixels.show();
      break;

      case 'z':pixels.fill(azul);
      pixels.show();
      break;
      
      case 'm':pixels.fill(morado);
      pixels.show();
      break;

      
      
    }
  }

}
