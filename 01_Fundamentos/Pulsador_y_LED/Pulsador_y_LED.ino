 int pulsador = 2; // tiene un resistencia de 10k 
 
void setup() {
  
  pinMode(13, OUTPUT);//resistencia de 330
  pinMode(pulsador, INPUT);
  
}


void loop() {
  if(digitalRead(pulsador) == HIGH){
  digitalWrite(9, LOW); 
  } else{
      digitalWrite(9, HIGH);    
  }                      
}
