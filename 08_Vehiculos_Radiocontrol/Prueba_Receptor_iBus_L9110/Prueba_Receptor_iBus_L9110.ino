// Versión modificada por mí a partir de un ejemplo público de la comunidad. Los cambios son la adaptación a mi hardware (pines, driver y rangos del radiocontrol) y la lógica de movimiento; la estructura general proviene del ejemplo original.
// Modificado por Miguel Angel Vargas Cobos.

#include <string.h>

#define IBUS_BUFFSIZE 32    // Max iBus packet size (2 byte header, 14 channels x 2 bytes, 2 byte checksum)
#define IBUS_MAXCHANNELS 6 // My TX only has 10 channels, no point in polling the rest

static uint8_t ibusIndex = 0;
static uint8_t ibus[IBUS_BUFFSIZE] = {0};
static uint16_t rcValue[IBUS_MAXCHANNELS];

static boolean rxFrameDone;
int ch1;
int ch2;
int ch3;
int ch4;

const int AIA = 3;
const int AIB = 5;
const int BIA = 6;
const int BIB = 11;

int neutralh = 1500;//PUT YOUR HIGH NEUTRAL VALUE HERE. REPLACE 1500  =~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~
int neutrall = 1420;//PUT YOUR LOW NEUTRAL VALUE HERE. REPLACE 1420  =~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~
int maxval = 1870; //PUT YOUR MAX VALUE HERE   REPLACE 1870           =~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~==~=~==~=~==~=~==~=~==~=~==~=~=
int minval = 1050;

void setup() 
{
  Serial.begin(115200); 
  Serial.println("setup done!");
 
  pinMode(AIA, OUTPUT);
  pinMode(AIB, OUTPUT);
  pinMode(BIA, OUTPUT);
  pinMode(BIB, OUTPUT);
}

void loop() {
  int sV1;    //These are all different speed values that will be mapped
  int sV2;
  int sV3;
  int sV4;
  int sV5;
  int sV6;
  
  readRx();
  
  int speedValue = pulseIn(ch3, HIGH); 
  int directionValue = pulseIn(ch2, HIGH);
  
  if (speedValue >= 1420 && speedValue <= 1500) {  
analogWrite(AIA,0);
analogWrite(AIB,0);         //motores en espera
delay(50);
}

if (speedValue > 1500 && directionValue >= 1420 && directionValue <= 1500){
  
  sV1 = map(speedValue, 1500, 1870, 140, 255);
  
  if(sV1 > 255){ //If the speed value is over 255 then set it to 255.                             .
        sV1 = 255;    //This prevents overpowering the motor if there is a pulsein glitch                         
      }
      
analogWrite(AIA,0);
analogWrite(AIB,sV1);
analogWrite(BIA,0);
analogWrite(BIB,sV1);    //hacia adelante
Serial.println("A");
delay(50);

}


if (directionValue > neutralh && speedValue > neutralh) {     //Speed value is forward, direction is right

      sV2 = map(speedValue, neutralh, maxval, 140, 255);    //RIGHT FORWARD

      if(sV2 > 255){
        sV2 = 255;
      }
      
analogWrite(AIA,0);
analogWrite(AIB,sV2);
analogWrite(BIA,sV2);
analogWrite(BIB,0);    //hacia adelante derecha
Serial.println("B");
delay(50);
    }

if (directionValue < neutrall && speedValue > neutralh) { //Speed is forward, Direction is left

      sV3 = map(speedValue, neutralh, maxval, 140, 255);    //LEFT FORWARD

      if(sV3 > 255){
        sV3 = 255;
      }
      
analogWrite(AIA,sV3);
analogWrite(AIB,0);
analogWrite(BIA,0);
analogWrite(BIB,sV3);    //hacia adelante izquierda
Serial.println("C");
delay(50);
    }

if (speedValue < neutrall && directionValue >= neutrall && directionValue <= neutralh) {      //Speed is reverse and direction value is centered

      sV4 = map(speedValue, neutrall, minval, 140, 255);      //REVERSE

      if(sV4 > 255){
        sV4 = 255;
      }

analogWrite(AIA,sV4);
analogWrite(AIB,0);
analogWrite(BIA,sV4);
analogWrite(BIB,0);          //reversa
Serial.println("D");
delay(50);
    }
}

void readRx()
{
  rxFrameDone = false;
  
  if (Serial.available())
  {
    uint8_t val = Serial.read();
    // Look for 0x2040 as start of packet
    if (ibusIndex == 0 && val != 0x20)
    {
      ibusIndex = 0;
      return;
    }
    if (ibusIndex == 1 && val != 0x40) 
    {
      ibusIndex = 0;
      return;
    }

    if (ibusIndex == IBUS_BUFFSIZE)
    {
      ibusIndex = 0;
      int high=3;
      int low=2;
      for(int i=0;i<IBUS_MAXCHANNELS; i++)
      {
        //left shift away the first 8 bits of the first byte and add the whole value of the previous one
        rcValue[i] = (ibus[high] << 8) + ibus[low];
        high += 2;
        low += 2;
      }
      ch1 = map(rcValue[2], 1000, 2000, 0, 255); 
      Serial.print("ch3:");
      Serial.print(ch1);
      Serial.print("     ");

      
      ch2 = map(rcValue[3], 2000, 1000, 0, 255);// direccion
      Serial.print("ch4:");
      Serial.print(ch2);
      Serial.print("     ");

     
      
      
      ch3 = map(rcValue[1], 2000, 1000, 0, 255); //acelerador
      Serial.print("ch2:");
      Serial.print(ch3);
      Serial.print("     ");

      

      
      ch4 = map(rcValue[7], 2000, 1000, 0, 255);
      Serial.print("ch1:");
      Serial.print(ch4);
      Serial.print("     ");




      
      Serial.println();
      rxFrameDone = true;
      return;
    }
    else
    {
      ibus[ibusIndex] = val;
      ibusIndex++;
    }
  }
}
