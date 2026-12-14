const int analogInPin = A0;
int resistorValue = 0;


void setup() {
  Serial.begin(9600);

}

void loop() {
  resistorValue = analogRead(analogInPin);
  Serial.print("sensor = ");
  Serial.println(resistorValue);
  delay(50);

}
