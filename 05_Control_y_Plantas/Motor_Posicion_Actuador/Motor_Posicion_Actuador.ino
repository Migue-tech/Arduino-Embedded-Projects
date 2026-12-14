//Codigo de arduino para el control del Motor para la posicion
const int ENA = 9;   // Pin PWM para control de velocidad motor A
const int IN3 = 8;   // Pin de dirección 1 motor A
const int IN4 = 7;   // Pin de dirección 2 motor A

int velocidad = 0;
int direccion = 1;
String inputString = "";
boolean stringComplete = false;

void setup() {
  
  pinMode(ENA, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  Serial.begin(57600);

}

void loop(){
  
  String pwmCom = Serial.readStringUntil('\n');
  
  
}
