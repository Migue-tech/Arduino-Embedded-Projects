// Versión modificada por mí a partir de un ejemplo público de la comunidad. Los cambios son la adaptación a mi hardware (pines, driver y rangos del radiocontrol) y la lógica de movimiento; la estructura general proviene del ejemplo original.
// Modificado por Miguel Angel Vargas Cobos.

#include <IBusBM.h>

IBusBM ibus;

int rcCH2 = 0;
int rcCH4 = 0;

const int AIA = 3;
const int AIB = 5;
const int BIA = 6;
const int BIB = 11;

int readChannel(byte channelInput, int minLimit, int maxLimit, int defaultValue) {
  uint16_t ch = ibus.readChannel(channelInput);
  if (ch < 100) return defaultValue;
  return map(ch, 1000, 2000, minLimit, maxLimit);
}
 
bool readSwitch(byte channelInput, bool defaultValue) {
  int intDefaultValue = (defaultValue) ? 100 : 0;
  int ch = readChannel(channelInput, 0, 100, intDefaultValue);
  return (ch > 50);
}

void setup() {
  Serial.begin(115200);

  ibus.begin(Serial1);

  pinMode(AIA, OUTPUT);
  pinMode(AIB, OUTPUT);
  pinMode(BIA, OUTPUT);
  pinMode(BIB, OUTPUT);

}

void loop() {
  
 int sV1;
 int sV2;
 int sV3;
 int sV4;
 int sV5;
 int sV6;
 
rcCH2 = readChannel(1, -100, 100, 0);
rcCH4 = readChannel(3, -100, 100, 0);

  Serial.print(" Ch2 = ");
  Serial.print(rcCH2);
  Serial.print(" Ch4 = ");
  Serial.print(rcCH4);

  
if ( rcCH2>= 0 && rcCH4 <= 0) {  
analogWrite(AIA,0);
analogWrite(AIB,0);         //motores en espera
delay(50);
}

if (rcCH2 > 0 && rcCH4 == 0){
  
  if(sV1 > 255){                             
        sV1 = 255;                             
      }
      
analogWrite(AIA,0);
analogWrite(AIB,sV1);
analogWrite(BIA,0);
analogWrite(BIB,sV1);          //hacia adelante
Serial.println("Forward");
delay(50);

}

if (rcCH2 < 0 && rcCH4 == 0){
  
  if (sV2 > 255){                             
        sV2 = 255;                             
      }
      
analogWrite(AIA,sV2);
analogWrite(AIB,0);
analogWrite(BIA,sV2);
analogWrite(BIB,0);          //hacia atraz
Serial.println("Backward");
delay(50);

}

if (rcCH2 > 0 && rcCH4 > 0){
  
  if (sV3 > 255){                             
        sV3 = 255;                             
      }
      
analogWrite(AIA,0);
analogWrite(AIB,sV3);
analogWrite(BIA,sV3);
analogWrite(BIB,0);          //hacia adelante derecha

delay(50);

}

if (rcCH2 > 0 && rcCH4 < 0){
  
  if (sV4 > 255){                             
        sV4 = 255;                             
      }
      
analogWrite(AIA,sV4);
analogWrite(AIB,0);
analogWrite(BIA,0);
analogWrite(BIB,sV4);          //hacia adelante izquierda

delay(50);

}










}
