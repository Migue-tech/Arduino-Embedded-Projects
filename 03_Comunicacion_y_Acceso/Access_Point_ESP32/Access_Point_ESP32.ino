
#include <WiFi.h>

const char* ssid = "SSID-04-ESP"; // SSID-04-ESP es el nombre de la red o access point el 04 por el grupo
const char* password = "TU_CONTRASENA_AQUI"; // escribe aquí la contraseña de tu red

// Set your Static IP address
IPAddress local_IP(172, 16, 0, 1);  //Direccion IP

IPAddress gateway(172, 16, 0, 10);     // Default Gateway

IPAddress subnet(255, 255, 255, 0);      // Mascara

void setup() {
  Serial.begin(115200);

  //WiFi.mode(WIFI_AP);
  
  WiFi.softAP(ssid, password); 
  WiFi.softAPConfig(local_IP, gateway,subnet);
  

                                     
  delay(100);

  Serial.println("Setup done");
}

void loop() {
  // put your main code here, to run repeatedly:

}
