#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// Pines para el NRF24L01
#define CE_PIN 9
#define CSN_PIN 10

RF24 radio(CE_PIN, CSN_PIN);

// Dirección del transmisor y receptor
const byte address1[6] = "1Node"; // Dirección del receptor
const byte address2[6] = "2Node"; // Dirección del transmisor

void setup() {
  Serial.begin(115200);
  radio.begin();
  radio.openWritingPipe(address1); // Enviar datos al receptor
  radio.openReadingPipe(1, address2); // Recibir datos del receptor (si fuera bidireccional)
  radio.setPALevel(RF24_PA_LOW); // Potencia baja para evitar interferencias
  radio.stopListening(); // Configurar en modo transmisor
}

void loop() {
  String dataToSend = "(23,45,1)"; // Mensaje a enviar
  if (radio.write(&dataToSend, sizeof(dataToSend))) {
    Serial.println("Mensaje enviado: " + dataToSend);
  } else {
    Serial.println("Error al enviar el mensaje");
  }
  delay(1000);
}
