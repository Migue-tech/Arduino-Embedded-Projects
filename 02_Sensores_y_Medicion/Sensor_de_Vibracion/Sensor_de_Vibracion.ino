int vibracion;
int led = 10;

void setup() {
 Serial.begin(9600);
 pinMode(led, OUTPUT);
 
}

void loop() {
  vibracion = analogRead(A0);
  if(vibracion < 1000){
    digitalWrite(led, HIGH);
    Serial.println("Vibracion Detectada");
    delay(50);
  }
  else{
    digitalWrite(led, LOW);
  }
}
