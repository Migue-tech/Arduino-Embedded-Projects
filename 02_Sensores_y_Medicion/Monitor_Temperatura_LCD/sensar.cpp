
#include "sensar.h"

extern float temp;
//extern float valor;
extern int sensortemp;

void sens(void){
 temp = analogRead(sensortemp);
 temp = (temp * 500.0) / 1024.0; 
}
