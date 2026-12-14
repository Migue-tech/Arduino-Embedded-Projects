/*Codigo desarrollado por: Miguel Angel Vargas*/

int sensortemp = A0;
float temp;
int pulsador = 2; // tiene un resistencia de 10k 
int led1 = 9;
int led2 = 10;

bool estado;

void setup() {
  Serial.begin(9600);
  pinMode(led1, OUTPUT);//resistencia de 330
  pinMode(led2, OUTPUT);
  pinMode(pulsador, INPUT);
}

void loop() {
  
  temp = analogRead(sensortemp);
  temp = (temp * 500.0) / 1024.0;
  Serial.print("Temperatura = ");
  Serial.println(temp);
  
  if(digitalRead(pulsador) == HIGH){
    estado = false;
    delay(50);
  }
  
  if(temp >= 30.0){
    digitalWrite(led1, HIGH);
    digitalWrite(led2, LOW);
   
  } else {
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
  }
  if(temp >= 40.0){
    estado = true; 
  }
  
  if(estado == true){
    parpadear();
  }
  
}


void parpadear(){
  digitalWrite(led1, HIGH);
  digitalWrite(led2, LOW);
  delay(200); // Esperar 0.2 segundos
  digitalWrite(led1, LOW);
  digitalWrite(led2, HIGH);
  delay(200);
}
