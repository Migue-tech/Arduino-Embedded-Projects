#include <Adafruit_NeoPixel.h>

#define PIN 6
#define NUM_LEDS 8

Adafruit_NeoPixel strip = Adafruit_NeoPixel(NUM_LEDS, PIN, NEO_GRB + NEO_KHZ800);

uint8_t counter = 0;

void setup() {
  strip.begin();
  strip.show(); // Inicializar todos los LEDs apagados
  strip.setBrightness(100);
}

/*
// Función para barrido de color
void colorWipe(uint32_t color, int wait) {
  for(int i = 0; i < strip.numPixels(); i++) {
    strip.setPixelColor(i, color);
    strip.show();
    delay(wait);
  }
}
*/
// Función para efecto teatro

/*
void theaterChase(uint32_t color, int wait) {
  for(int a = 0; a < 10; a++) {
    for(int b = 0; b < 3; b++) {
      strip.clear();
      for(int c = b; c < strip.numPixels(); c += 3) {
        strip.setPixelColor(c, color);
      }
      strip.show();
      delay(wait);
    }
  }
}
*/
  uint32_t rojopast = strip.Color(236, 64, 122);

void efectoLatido() {
  uint8_t beat = 128 + 127 * sin(counter * 0.1);
  counter++;
  
  for(int i = 0; i < NUM_LEDS; i++) {
    uint8_t attenuation = map(i, 0, NUM_LEDS-1, 100, 20);
    uint8_t brightness = (beat * attenuation) / 100;
    
    // Usar rojopast directamente con setBrightness temporal
    strip.setBrightness(brightness);
    strip.setPixelColor(i, rojopast);
  }
  
  strip.show();
  strip.setBrightness(100); // Restaurar brillo original
  delay(30);
}

void loop() {
  // Ejecutar diferentes efectos
  //colorWipe(rojopast, 300);    // Rojo
  //colorWipe(strip.Color(0, 0, 0), 300);    // Rojo


  efectoLatido();
  //theaterChase(strip.Color(127, 127, 127), 300); // Blanco



}
