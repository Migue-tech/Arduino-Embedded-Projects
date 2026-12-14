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

// Variables para almacenar los datos recibidos
int temperatura = 0;
int humedad = 0;
int cajas = 0;

void setup() {
  Serial.begin(115200);
  radio.begin();
  radio.openWritingPipe(address2); // Enviar datos al transmisor (si fuera bidireccional)
  radio.openReadingPipe(1, address1); // Recibir datos del transmisor
  radio.setPALevel(RF24_PA_LOW); // Potencia baja para evitar interferencias
  radio.startListening(); // Configurar en modo receptor
}

void loop() {
  if (radio.available()) {
    char receivedData[32] = ""; // Buffer para el mensaje recibido
    radio.read(&receivedData, sizeof(receivedData)); // Leer datos

    // Mostrar mensaje recibido
    Serial.print("Mensaje recibido: ");
    Serial.println(receivedData);

    // Procesar los datos recibidos (formato: "(23,45,1)")
    sscanf(receivedData, "(%d,%d,%d)", &temperatura, &humedad, &cajas);

    // Mostrar las variables extraídas
    Serial.println("Datos procesados:");
    Serial.print("Temperatura: ");
    Serial.println(temperatura);
    Serial.print("Humedad: ");
    Serial.println(humedad);
    Serial.print("Cajas: ");
    Serial.println(cajas);
  }
}
