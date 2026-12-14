
int sensortemp = A0;
float temp;

void setup() {
  Serial.begin(9600);

}

void loop() {
  temp = analogRead(sensortemp);

  temp = (temp * 500.0) / 1024.0;
  Serial.print("Temperatura = ");
  Serial.println(temp);
  delay(100);

}

//FORMULAS

//(temp* (500.0/ 1023.0)); pdf

//(temp * 500.0) / 1024.0; otro 

//(5.0 * temp * 100.0)/1024.0; mia
  
