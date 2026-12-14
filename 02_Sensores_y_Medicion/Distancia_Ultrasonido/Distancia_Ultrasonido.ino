int trig = 2;
int echo = 3;
int tiempo;
float distancia;
int LED = 10;

void setup()
{
  Serial.begin(9600);
  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
}

void loop()
{
  digitalWrite(trig,HIGH);
  delay(1);
  digitalWrite (trig, LOW);
  tiempo=pulseIn(echo,HIGH);
  distancia=tiempo/58.2;
  Serial.println(distancia);
  delay(100);
  
  if (distancia<=30.0)
  {
    digitalWrite (LED,HIGH);
  }
  if (distancia>30.0)
  {
    digitalWrite(LED,LOW);
  }
  
}
