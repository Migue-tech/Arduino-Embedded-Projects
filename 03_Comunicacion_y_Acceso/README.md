# Comunicación inalámbrica y control de acceso

Sistemas con tarjetas RFID (peaje con saldo), enlace de radio nRF24L01 entre dos placas y un punto de acceso WiFi con ESP32.

## Contenido

- [Peaje_RFID](#peaje_rfid) — Peaje automático con tarjetas RFID, saldo en la tarjeta, LCD, servo y semáforo de proximidad
- [Escritura_Tarjeta_RFID](#escritura_tarjeta_rfid) — Programa el nombre y el saldo inicial en una tarjeta RFID
- [Transmisor_NRF24L01](#transmisor_nrf24l01) — Envía datos por radio con un módulo nRF24L01
- [Receptor_NRF24L01](#receptor_nrf24l01) — Recibe los datos del transmisor nRF24L01
- [Access_Point_ESP32](#access_point_esp32) — Crea una red WiFi con el ESP32 como punto de acceso

## Peaje_RFID

**Qué hace:** Peaje automático con tarjetas RFID, saldo en la tarjeta, LCD, servo y semáforo de proximidad.

**Para qué sirve:** Simula un peaje: reconoce al usuario, descuenta el valor del peaje del saldo guardado en la propia tarjeta y abre la barrera.

**Cómo funciona:** Lee el nombre (bloque 58) y el saldo (bloque 61) de una tarjeta MIFARE. Si el saldo cubre el peaje (11 500) lo descuenta, escribe el nuevo saldo en la tarjeta, compara el UID con los usuarios autorizados y abre la barrera con el servo. Un sensor ultrasónico enciende tres LED cuando hay un vehículo a 9 cm o menos. La tarjeta se prepara con el sketch `Escritura_Tarjeta_RFID`.

**Placa:** Arduino Uno

**Hardware:** Lector RFID RC522, tarjetas MIFARE, LCD 20×4 I²C (0x27), servomotor, sensor HC-SR04, tres LED

**Conexiones:** RC522: SS en el pin 10 y RST en el pin 9 (SPI); servo en el pin 5; TRIG en el pin 2 y ECHO en el pin 3; LED en los pines 7, 6 y 4.

**Librerías:** MFRC522, LiquidCrystal_I2C, Servo

**Código:** [`Peaje_RFID/`](Peaje_RFID/)

---

## Escritura_Tarjeta_RFID

**Qué hace:** Programa el nombre y el saldo inicial en una tarjeta RFID.

**Para qué sirve:** Prepara las tarjetas que usa el sketch `Peaje_RFID`.

**Cómo funciona:** Espera una tarjeta, se autentica con la clave por defecto y escribe el nombre en el bloque 58 y el saldo en el bloque 61. Para programar otro usuario se comenta el bloque del primero y se activa el del segundo.

**Placa:** Arduino Uno

**Hardware:** Lector RFID RC522, tarjetas MIFARE

**Conexiones:** RC522: SS en el pin 10 y RST en el pin 9 (SPI).

**Librerías:** MFRC522

**Código:** [`Escritura_Tarjeta_RFID/`](Escritura_Tarjeta_RFID/)

---

## Transmisor_NRF24L01

**Qué hace:** Envía datos por radio con un módulo nRF24L01.

**Para qué sirve:** Enlace inalámbrico punto a punto, por ejemplo para enviar temperatura, humedad y número de cajas desde un nodo remoto.

**Cómo funciona:** Configura el módulo como transmisor con potencia baja y envía cada segundo el texto `(23,45,1)`, que representa temperatura, humedad y cajas. Informa por serie si el envío se confirmó.

**Placa:** Arduino Uno

**Hardware:** Módulo nRF24L01

**Conexiones:** CE en el pin 9; CSN en el pin 10; SPI.

**Librerías:** RF24

**Código:** [`Transmisor_NRF24L01/`](Transmisor_NRF24L01/)

---

## Receptor_NRF24L01

**Qué hace:** Recibe los datos del transmisor nRF24L01.

**Para qué sirve:** Extremo receptor del enlace de `Transmisor_NRF24L01`.

**Cómo funciona:** Se queda escuchando; al llegar un mensaje lo imprime y extrae los tres valores con `sscanf` en el formato `(temperatura,humedad,cajas)`.

**Placa:** Arduino Uno

**Hardware:** Módulo nRF24L01

**Conexiones:** CE en el pin 9; CSN en el pin 10; SPI.

**Librerías:** RF24

**Código:** [`Receptor_NRF24L01/`](Receptor_NRF24L01/)

---

## Access_Point_ESP32

**Qué hace:** Crea una red WiFi con el ESP32 como punto de acceso.

**Para qué sirve:** Práctica de Telecomunicaciones II: montar una red local con IP fija.

**Cómo funciona:** Inicia el ESP32 en modo punto de acceso con el SSID del grupo, la dirección 172.16.0.1, la puerta de enlace 172.16.0.10 y la máscara 255.255.255.0. **La contraseña de la red se sustituyó por un marcador: escribe la tuya antes de cargarlo.**

**Placa:** ESP32

**Hardware:** ESP32

**Conexiones:** Sin conexiones externas.

**Librerías:** WiFi (incluida en el núcleo ESP32)

**Código:** [`Access_Point_ESP32/`](Access_Point_ESP32/)

---

[← Volver al índice general](../README.md)
