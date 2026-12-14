int led = 6;
int brillo = 10;


void setup() {
 pinMode(led,OUTPUT);
 
}

void loop() {
 analogWrite(led,brillo);
  brillo = brillo+brillo;
 delay(1000);

}
