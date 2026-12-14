
int finalcarrera = 2;
int dato = 0;
int led = 13;


void setup() {
  Serial.begin(9600);
  pinMode(led, OUTPUT);
  pinMode(finalcarrera, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(finalcarrera), encenderLed, FALLING);
  
}

void loop() {

}
void encenderLed(){
  digitalWrite(led, !digitalRead(led));
  Serial.println("hola");
  digitalWrite(led, !digitalRead(led));

}
