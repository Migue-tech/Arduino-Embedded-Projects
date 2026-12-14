//ESCRIBIR
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9
MFRC522 rfid(SS_PIN, RST_PIN);

MFRC522::MIFARE_Key key;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  // Prepara la clave por defecto (FFFFFFFFFFFF)
  for (byte i = 0; i < 6; i++) key.keyByte[i] = 0xFF;

  Serial.println("Acerca la tarjeta RFID...");

  // Esperar a que se acerque una tarjeta
  while (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial());

//PROGRAMACION DE USUARIOS CON SALDO

 // Bloque 63: Usuario "1"
 /*
  byte block58[16] = {'M', 'i', 'g', 'u', 'e', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
  writeBlock(58, block58);
*/

//Para escribir el segundo usuario se debe descomentar y cometar el primer usuario
   // Bloque 58: Usuario "2"   /*   lo que se va a cometar */

 
  byte block58[16] = {'K', 'e', 'v', 'i', 'n', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
  writeBlock(58, block58);
  
  
  // Bloque 61: Saldo "1000000"
  byte block61[16] = {'1', '0', '0', '0', '0', '0', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
  writeBlock(61, block61);

  Serial.println("Escritura completada.");
  rfid.PICC_HaltA();  // Detener la comunicación con la tarjeta
}

void loop() {
  
}

void writeBlock(byte blockAddr, byte* data) {
  MFRC522::StatusCode status;
  
  // Autenticación para escribir
  status = rfid.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockAddr, &key, &(rfid.uid));
  if (status != MFRC522::STATUS_OK) {
    Serial.print(F("Autenticación fallida al escribir en el bloque: "));
    Serial.println(rfid.GetStatusCodeName(status));
    return;
  }

  // Escribir en el bloque
  status = rfid.MIFARE_Write(blockAddr, data, 16);
  if (status != MFRC522::STATUS_OK) {
    Serial.print(F("Error escribiendo en el bloque: "));
    Serial.println(rfid.GetStatusCodeName(status));
  } else {
    Serial.print(F("Escritura exitosa en el bloque "));
    Serial.println(blockAddr);
  }
}
