int pinpres = A0;
int fuerza;
int led = 10;


void setup() {
 pinMode(led, OUTPUT);
 Serial.begin(9600);

}

void loop() {
 fuerza = analogRead(pinpres);
 Serial.print("Presion = " );
 Serial.println(fuerza);
 if(fuerza > 350){
  digitalWrite(led, HIGH);
 }
 else {
  digitalWrite(led, LOW);
  }
}
