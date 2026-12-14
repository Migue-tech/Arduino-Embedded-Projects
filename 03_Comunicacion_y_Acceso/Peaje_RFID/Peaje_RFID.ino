//LEER
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h> 

#define SS_PIN 10
#define RST_PIN 9

LiquidCrystal_I2C lcd(0x27,20,4);

MFRC522 rfid(SS_PIN, RST_PIN);

MFRC522::MIFARE_Key key;

byte LecturaUID[4];         // crea array para almacenar el UID leido
byte Usuario1[4]= {0x00, 0x00, 0x00, 0x00} ;    // REEMPLAZA con el UID de tu tarjeta
byte Usuario2[4]= {0x00, 0x00, 0x00, 0x00} ;    // REEMPLAZA con el UID de tu llavero

Servo servo;

int trig = 2;
int echo = 3;
int tiempo;
float distancia;
int Led1 = 7;
int Led2 = 6;
int Led3 = 4;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(trig,OUTPUT); 
  pinMode(echo,INPUT);
  
  lcd.init();            //Se inicializa la pantalla lcd con el nombre del sistema
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,1);
  lcd.print("Bienvenido al Peaje");
  delay(800);

  // Prepara la clave por defecto (FFFFFFFFFFFF)
  for (byte i = 0; i < 6; i++) key.keyByte[i] = 0xFF;

  Serial.println("Acerca la tarjeta RFID...");
  
  servo.attach(5);      // Sevo asociado al pin 4 y lleva a 170 grados
  servo.write(180); 
 
}

void loop() {
   lcd.clear();
   lcd.setCursor(0,0);
   lcd.print("Acerque su Tag RFID"); 

//Luces
  digitalWrite(trig,HIGH);
  delay(1);
  digitalWrite (trig, LOW);
  tiempo=pulseIn(echo,HIGH);
  distancia=tiempo/58.2;
  Serial.println(distancia);
  delay(100);
  
  if (distancia<=9.0)
  {
    digitalWrite (Led1,HIGH);
    digitalWrite (Led2,HIGH);
    digitalWrite (Led3,HIGH);
  }else {
     digitalWrite (Led1,LOW);
    digitalWrite (Led2,LOW);
    digitalWrite (Led3,LOW);   
  }


  // Esperar a que se acerque una tarjeta
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return; // No hay tarjeta presente, esperar a la próxima iteración
  }

// Leer y mostrar datos de los bloques 12, 16, 20 y 24
  String nombre = readBlock(58, "Nombre");
  long saldo = readBlockAndGetSaldo(61); // Leer el saldo como long

  // Verificar si la lectura del saldo fue exitosa
  if (saldo >= 0) {
    
    lcd.clear();
    lcd.setCursor(0,0);
    
    Serial.print("Nombre: ");
    Serial.println(nombre);
    lcd.print("Nombre: ");
    lcd.print(nombre);
    
    Serial.print("Saldo actual: ");
    Serial.println(saldo);
    lcd.setCursor(0,1);
    lcd.print("Saldo actual: ");
    lcd.setCursor(0,2);
    lcd.print(saldo);
    delay(1000);
    


    // Monto a cobrar
    long cobrar = 11500;

    // Verificar si hay saldo suficiente
    if (saldo >= cobrar) {
      saldo -= cobrar; // Restar el cobro
      Serial.print("Saldo Restante ");
      Serial.print(cobrar);
      Serial.print(": ");
      Serial.println(saldo);
      lcd.setCursor(0,3);
      lcd.print("Saldo Actual:");
      lcd.print(saldo);

      // Escribir el nuevo saldo en la tarjeta
      if (writeSaldoToCard(61, saldo)) {
        Serial.println("Saldo actualizado en la tarjeta.");

      } else {
        Serial.println("Error al actualizar el saldo en la tarjeta.");
        lcd.setCursor(0,3);
        lcd.print("Error al cobrar");
      }
    } else {
      Serial.println("Saldo insuficiente.");
      lcd.setCursor(0,3);
      lcd.print("Saldo Insuficiente");
    }
 Serial.print("UID:");       // muestra texto UID:
    for (byte i = 0; i < rfid.uid.size; i++) { // bucle recorre de a un byte por vez el UID
      if (rfid.uid.uidByte[i] < 0x10){   // si el byte leido es menor a 0x10
        Serial.print(" 0");       // imprime espacio en blanco y numero cero
        }
        else{           // sino
          Serial.print(" ");        // imprime un espacio en blanco
          }
          Serial.print(rfid.uid.uidByte[i], HEX);    // imprime el byte del UID leido en hexadecimal
          LecturaUID[i]=rfid.uid.uidByte[i];     // almacena en array el byte del UID leido      
          }
          
          Serial.print("\t");         // imprime un espacio de tabulacion             
                    
          if(comparaUID(LecturaUID, Usuario1) && saldo >= cobrar){   // llama a funcion comparaUID con Usuario1
            Serial.println("Bienvenido Usuario 1"); // si retorna verdadero muestra texto bienvenida

            abrirPuerta();
            }
          else if(comparaUID(LecturaUID, Usuario2) &&saldo >= cobrar){ // llama a funcion comparaUID con Usuario2
            Serial.println("Bienvenido Usuario 2"); // si retorna verdadero muestra texto bienvenida
            abrirPuerta();   
            }
           else     {      // si retorna falso
            Serial.println("Usuario no reconocido");    // muestra texto equivalente a acceso denegado 
           }
                 // rfid.PICC_HaltA();     // detiene comunicacion con tarjeta                
}
  rfid.PICC_HaltA();  // Detener la comunicación con la tarjeta
  rfid.PCD_StopCrypto1();  // Detener la encriptación
  delay(1000); // Esperar un segundo antes de volver a buscar la tarjeta
}

boolean comparaUID(byte lectura[],byte usuario[]){
  for (byte i=0; i < rfid.uid.size; i++){    // bucle recorre de a un byte por vez el UID
  if(lectura[i] != usuario[i])        // si byte de UID leido es distinto a usuario
    return(false);          // retorna falso
 }
  return(true);           // si los 4 bytes coinciden retorna verdadero
}// funcion comparaUID

String readBlock(byte blockAddr, const char* label) {
  MFRC522::StatusCode status;
  byte buffer[18];
  byte size = sizeof(buffer);
  
  // Autenticación para leer
  status = rfid.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockAddr, &key, &(rfid.uid));
  if (status != MFRC522::STATUS_OK) {
    Serial.print(F("Autenticación fallida al leer el bloque: "));
    Serial.println(rfid.GetStatusCodeName(status));
    return ""; // Retornar cadena vacía en caso de error
  }

  // Leer del bloque
  status = rfid.MIFARE_Read(blockAddr, buffer, &size);
  if (status != MFRC522::STATUS_OK) {
    Serial.print(F("Error leyendo el bloque: "));
    Serial.println(rfid.GetStatusCodeName(status));
    return ""; // Retornar cadena vacía en caso de error
  }

  // Convertir el contenido del buffer a una cadena de texto
  String data = "";
  for (byte i = 0; i < 16; i++) {
    if (buffer[i] != 0x00) {
      data += (char)buffer[i];
    }
  }

  return data; // Retornar la cadena leída
}

long readBlockAndGetSaldo(byte blockAddr) {
  MFRC522::StatusCode status;
  byte buffer[18];
  byte size = sizeof(buffer);
  
  // Autenticación para leer
  status = rfid.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockAddr, &key, &(rfid.uid));
  if (status != MFRC522::STATUS_OK) {
    Serial.print(F("Autenticación fallida al leer el bloque: "));
    Serial.println(rfid.GetStatusCodeName(status));
    return -1; // Retornar -1 en caso de error
  }

  // Leer del bloque
  status = rfid.MIFARE_Read(blockAddr, buffer, &size);
  if (status != MFRC522::STATUS_OK) {
    Serial.print(F("Error leyendo el bloque: "));
    Serial.println(rfid.GetStatusCodeName(status));
    return -1; // Retornar -1 en caso de error
  }

  // Convertir los primeros 6 caracteres del buffer a un número
  char saldoStr[7]; // Para los primeros 6 caracteres + terminador nulo
  for (byte i = 0; i < 6; i++) {
    saldoStr[i] = (char)buffer[i]; // Tomar los primeros 6 caracteres del buffer
  }
  saldoStr[6] = '\0'; // Terminador nulo

  // Convertir la cadena de texto a un número
  long saldo = atol(saldoStr); // Usar atol para convertir la cadena a long

  return saldo; // Retornar el saldo como long
}

bool writeSaldoToCard(byte blockAddr, long saldo) {
  MFRC522::StatusCode status;
  byte buffer[16] = {0}; // Limpiar el buffer

  // Convertir el saldo a cadena de 6 caracteres
  String saldoStr = String(saldo);
  while (saldoStr.length() < 6) {
    saldoStr = "0" + saldoStr;  // Añadir ceros a la izquierda si es necesario
  }

  // Copiar la cadena al buffer
  saldoStr.toCharArray((char*)buffer, 7); // 6 caracteres + 1 terminador nulo

  // Autenticación para escribir
  status = rfid.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockAddr, &key, &(rfid.uid));
  if (status != MFRC522::STATUS_OK) {
    Serial.print(F("Autenticación fallida al escribir en el bloque: "));
    Serial.println(rfid.GetStatusCodeName(status));
    return false; // Fallo en la autenticación
  }

  // Escribir en el bloque
  status = rfid.MIFARE_Write(blockAddr, buffer, sizeof(buffer));
  if (status != MFRC522::STATUS_OK) {
    Serial.print(F("Error escribiendo en el bloque: "));
    Serial.println(rfid.GetStatusCodeName(status));
    return false; // Fallo al escribir
  }

  return true; // Escritura exitosa
}

void abrirPuerta() {
 
  servo.write(90);       // Abrir la puerta 
  delay(5000);             // Tiempo de la puerta abierta

  servo.write(180);       // Cierra puerta 
  delay(500);
}
