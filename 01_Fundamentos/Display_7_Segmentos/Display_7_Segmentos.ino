int a = 2;
int b = 3;
int c = 4;
int d = 5;
int e = 6;
int g = 8;
int f = 7;

int led1 = 9;
int led2 = 10;
int led3 = 11;
int led4 = 12;


void setup() {
  
  pinMode(a, OUTPUT);
  pinMode(b, OUTPUT);
  pinMode(c, OUTPUT);
  pinMode(d, OUTPUT);
  pinMode(e, OUTPUT);
  pinMode(f, OUTPUT);
  pinMode(g, OUTPUT);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
  
}
void loop() {
  //0
  digitalWrite(a, LOW);  
  digitalWrite(b, LOW);     
  digitalWrite(c, LOW);  
  digitalWrite(d, LOW);  
  digitalWrite(e, LOW);
  digitalWrite(f, LOW);
  digitalWrite(g, HIGH);  
  
  digitalWrite(led1, LOW);  
  digitalWrite(led2, LOW);     
  digitalWrite(led3, LOW);  
  digitalWrite(led4, LOW);

  delay(1000); 
   
  //1   
     
  digitalWrite(a, HIGH);  
  digitalWrite(b, LOW);     
  digitalWrite(c, LOW);  
  digitalWrite(d, HIGH);  
  digitalWrite(e, HIGH);
  digitalWrite(f, HIGH);
  digitalWrite(g, HIGH); 
  
  digitalWrite(led1, HIGH);  
  digitalWrite(led2, LOW);     
  digitalWrite(led3, LOW);  
  digitalWrite(led4, HIGH);
  delay(2000);  
  
  //2
  
  digitalWrite(a, LOW);  
  digitalWrite(b, LOW);     
  digitalWrite(c, HIGH);  
  digitalWrite(d, LOW);  
  digitalWrite(e, LOW);
  digitalWrite(f, HIGH);
  digitalWrite(g, LOW);
  digitalWrite(led1, LOW);  
  digitalWrite(led2, LOW);     
  digitalWrite(led3, HIGH);  
  digitalWrite(led4, LOW);
  delay(2000);  
  
  //3
  
  digitalWrite(a, LOW);  
  digitalWrite(b, LOW);     
  digitalWrite(c, LOW);  
  digitalWrite(d, LOW);  
  digitalWrite(e, HIGH);
  digitalWrite(f, HIGH);
  digitalWrite(g, LOW);
    digitalWrite(led1, LOW);  
  digitalWrite(led2, LOW);     
  digitalWrite(led3, HIGH);  
  digitalWrite(led4, HIGH);
  delay(2000);  

  //4
  
  digitalWrite(a, HIGH);  
  digitalWrite(b, LOW);     
  digitalWrite(c, LOW);  
  digitalWrite(d, HIGH);  
  digitalWrite(e, HIGH);
  digitalWrite(f, LOW);
  digitalWrite(g, LOW);
    digitalWrite(led1, LOW);  
  digitalWrite(led2, HIGH);     
  digitalWrite(led3, LOW);  
  digitalWrite(led4, LOW);
  delay(2000);  
  
  //5
  
  digitalWrite(a, LOW);  
  digitalWrite(b, HIGH);     
  digitalWrite(c, LOW);  
  digitalWrite(d, LOW);  
  digitalWrite(e, HIGH);
  digitalWrite(f, LOW);
  digitalWrite(g, LOW);
    digitalWrite(led1, LOW);  
  digitalWrite(led2, HIGH);     
  digitalWrite(led3, LOW);  
  digitalWrite(led4, HIGH);
  delay(2000);  

  //6
  
  digitalWrite(a, LOW);  
  digitalWrite(b, HIGH);     
  digitalWrite(c, LOW);  
  digitalWrite(d, LOW);  
  digitalWrite(e, LOW);
  digitalWrite(f, LOW);
  digitalWrite(g, LOW);
    digitalWrite(led1, LOW);  
  digitalWrite(led2, HIGH);     
  digitalWrite(led3, HIGH);  
  digitalWrite(led4, LOW);
  delay(2000);
  
  //7
  
  digitalWrite(a, LOW);  
  digitalWrite(b, LOW);     
  digitalWrite(c, LOW);  
  digitalWrite(d, HIGH);  
  digitalWrite(e, HIGH);
  digitalWrite(f, HIGH);
  digitalWrite(g, HIGH);
  
  digitalWrite(led1, LOW);  
  digitalWrite(led2, HIGH);     
  digitalWrite(led3, HIGH);  
  digitalWrite(led4, HIGH);
  delay(2000);

  //8
  
  digitalWrite(a, LOW);  
  digitalWrite(b, LOW);     
  digitalWrite(c, LOW);  
  digitalWrite(d, LOW);  
  digitalWrite(e, LOW);
  digitalWrite(f, LOW);
  digitalWrite(g, LOW);
  
  digitalWrite(led1, HIGH);  
  digitalWrite(led2, LOW);     
  digitalWrite(led3, LOW);  
  digitalWrite(led4, LOW);
  delay(2000);

  //9
  
  digitalWrite(a, LOW);  
  digitalWrite(b, LOW);     
  digitalWrite(c, LOW);  
  digitalWrite(d, LOW);  
  digitalWrite(e, HIGH);
  digitalWrite(f, LOW);
  digitalWrite(g, LOW);
   
  digitalWrite(led1, HIGH);  
  digitalWrite(led2, LOW);     
  digitalWrite(led3, LOW);  
  digitalWrite(led4, HIGH);
  delay(2000);

  //A
  
  digitalWrite(a,LOW);
  digitalWrite(b,LOW);
  digitalWrite(c,LOW);
  digitalWrite(d,HIGH);
  digitalWrite(e,LOW);
  digitalWrite(f,LOW);
  digitalWrite(g,LOW);
  digitalWrite(led1, HIGH);  
  digitalWrite(led2, LOW);     
  digitalWrite(led3, HIGH);
  digitalWrite(led4, LOW);
  delay(2000);   
  
  //B
  
  digitalWrite(a,HIGH);
  digitalWrite(b,HIGH);
  digitalWrite(c,LOW);
  digitalWrite(d,LOW);
  digitalWrite(e,LOW);
  digitalWrite(f,LOW);
  digitalWrite(g,LOW);
   
  digitalWrite(led1, HIGH);  
  digitalWrite(led2, LOW);     
  digitalWrite(led3, HIGH);  
  digitalWrite(led4, HIGH);
  delay(2000); 
  
  //C
  
  digitalWrite(a,LOW);
  digitalWrite(b,HIGH);
  digitalWrite(c,HIGH);
  digitalWrite(d,LOW);
  digitalWrite(e,LOW);
  digitalWrite(f,LOW);
  digitalWrite(g,HIGH);
 
  digitalWrite(led1, HIGH);  
  digitalWrite(led2, HIGH);     
  digitalWrite(led3, LOW);  
  digitalWrite(led4, LOW);
  delay(2000); 
  
  //D

  digitalWrite(a,HIGH);
  digitalWrite(b,LOW);
  digitalWrite(c,LOW);
  digitalWrite(d,LOW);
  digitalWrite(e,LOW);
  digitalWrite(f,HIGH);
  digitalWrite(g,LOW);
  
  digitalWrite(led1, HIGH);  
  digitalWrite(led2, HIGH);     
  digitalWrite(led3, LOW);  
  digitalWrite(led4, HIGH);
  delay(2000); 
  
  //E
  
  digitalWrite(a,LOW);
  digitalWrite(b,HIGH);
  digitalWrite(c,HIGH);
  digitalWrite(d,LOW);
  digitalWrite(e,LOW);
  digitalWrite(f,LOW);
  digitalWrite(g,LOW);
  
  digitalWrite(led1, HIGH);  
  digitalWrite(led2, HIGH);     
  digitalWrite(led3, HIGH);  
  digitalWrite(led4, LOW);
  delay(2000); 
  
  //F
  
  digitalWrite(a,LOW);
  digitalWrite(b,HIGH);
  digitalWrite(c,HIGH);
  digitalWrite(d,HIGH);
  digitalWrite(e,LOW);
  digitalWrite(f,LOW);
  digitalWrite(g,LOW);
  
  digitalWrite(led1, HIGH);  
  digitalWrite(led2, HIGH);     
  digitalWrite(led3, HIGH);  
  digitalWrite(led4, HIGH);
  delay(2000);  
  
}
