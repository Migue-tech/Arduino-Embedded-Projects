const int AIA = 3;
const int AIB = 5;
int speed = 51;

void setup () {
pinMode (AIA, OUTPUT);
pinMode (AIB, OUTPUT);

}
void loop() {

analogWrite(AIB,0);
analogWrite(AIB,speed);
delay(2000);

speed = speed + 51;
if (speed > 255)speed = 51;
}
