# Arduino Embedded Projects

![Sketches](https://img.shields.io/badge/sketches-74-0A7EA4) ![Categorías](https://img.shields.io/badge/categor%C3%ADas-8-0A7EA4) ![Arduino](https://img.shields.io/badge/Arduino-Uno%20%7C%20Mega-00979D?logo=arduino&logoColor=white) ![ESP32](https://img.shields.io/badge/ESP32-Espressif-E7352C?logo=espressif&logoColor=white) ![C++](https://img.shields.io/badge/C%2B%2B-Arduino-00599C?logo=cplusplus&logoColor=white)

Colección documentada de **74 sketches** para Arduino y ESP32 desarrollados por **Miguel Angel Vargas Cobos** durante su formación universitaria. Abarca electrónica básica, instrumentación, robótica móvil, control automático de procesos, comunicaciones inalámbricas y procesamiento digital de señales.

Cada sketch está explicado: qué hace, para qué sirve, cómo funciona, qué hardware necesita y a qué pines se conecta, de modo que se pueda reproducir sin leer el código primero.

## Contenido

- [Categorías](#categorías)
- [Proyectos destacados](#proyectos-destacados)
- [Plataformas y hardware](#plataformas-y-hardware)
- [Inicio rápido](#inicio-rápido)
- [Estructura y convenciones](#estructura-y-convenciones)
- [Librerías](#librerías)
- [Estado y alcance](#estado-y-alcance)
- [Repositorios relacionados](#repositorios-relacionados)
- [Autor](#autor)

## Categorías

| # | Categoría | Sketches | Qué encontrarás |
|---|---|:--:|---|
| 01 | [Fundamentos de electrónica digital y analógica](01_Fundamentos/README.md) | 11 | Ejercicios básicos de entradas y salidas: LED, pulsadores, potenciómetros, comunicación serie, interrupciones, pantallas y multiplexación. |
| 02 | [Sensores y medición](02_Sensores_y_Medicion/README.md) | 14 | Lectura y acondicionamiento de sensores de temperatura, distancia, luz, fuerza, presión, vibración y celda de carga, con visualización por monitor serie o LCD y acciones sencillas sobre actuadores. |
| 03 | [Comunicación inalámbrica y control de acceso](03_Comunicacion_y_Acceso/README.md) | 5 | Sistemas con tarjetas RFID (peaje con saldo), enlace de radio nRF24L01 entre dos placas y un punto de acceso WiFi con ESP32. |
| 04 | [Robótica y movimiento](04_Robotica_y_Movimiento/README.md) | 12 | Robots móviles con puente H, seguidor de línea, detección de obstáculos y polvo, giro con giroscopio y un brazo robótico con servomotores, junto con pruebas básicas de motores. |
| 05 | [Control automático, plantas y adquisición de datos](05_Control_y_Plantas/README.md) | 20 | Código de laboratorio para identificar y controlar procesos reales: motor DC con MATLAB, plantas de temperatura y de nivel de dos tanques, control de potencia con TRIAC y adquisición de datos por puerto serie. |
| 06 | [ESP32 y procesamiento digital de señales](06_ESP32_Procesamiento_Digital/README.md) | 4 | Generación y filtrado de señales en tiempo real con el ESP32: temporizador por hardware, ADC, DAC y ecuaciones de diferencia. |
| 07 | [Iluminación LED (proyecto Reconexión)](07_Iluminacion_LED/README.md) | 3 | Firmware de la tira LED WS2812 del proyecto Reconexión (CDIO III). |
| 08 | [Vehículos con radiocontrol (versiones modificadas)](08_Vehiculos_Radiocontrol/README.md) | 5 | Carros controlados con un radiocontrol FlySky mediante señal PWM (`pulseIn`) o protocolo iBus. |

## Proyectos destacados

| Proyecto | Descripción |
|---|---|
| [`Planta_Nivel_PID`](05_Control_y_Plantas/Planta_Nivel_PID/) | Control PID del nivel de un tanque con bomba y sensor ultrasónico. |
| [`Control_Bola_TRIAC_Proporcional`](05_Control_y_Plantas/Control_Bola_TRIAC_Proporcional/) | Levitación neumática de una bola con control de fase de un soplador de CA mediante TRIAC. |
| [`Planta_Temperatura_PID`](05_Control_y_Plantas/Planta_Temperatura_PID/) | Control PID de temperatura con LM35 y actuadores de potencia. |
| [`Motor_ID_en_Linea_MATLAB`](05_Control_y_Plantas/Motor_ID_en_Linea_MATLAB/) | Adquisición de voltaje y velocidad de un motor DC para identificarlo con MATLAB. |
| [`Peaje_RFID`](03_Comunicacion_y_Acceso/Peaje_RFID/) | Peaje automático con tarjetas RFID, saldo en la tarjeta, LCD, servo y detección de vehículo. |
| [`Medicion_Temperatura_Multisensor`](02_Sensores_y_Medicion/Medicion_Temperatura_Multisensor/) | Comparación de cuatro sensores de temperatura (LM35, PT100, DHT11 y DS18B20). |
| [`ESP32_Filtro_FIR`](06_ESP32_Procesamiento_Digital/ESP32_Filtro_FIR/) | Filtro FIR de 201 coeficientes en tiempo real con ADC y DAC del ESP32. |
| [`Robot_Seguidor_de_Linea_y_Obstaculos`](04_Robotica_y_Movimiento/Robot_Seguidor_de_Linea_y_Obstaculos/) | Robot que sigue una línea y esquiva obstáculos con infrarrojos y ultrasonido. |
| [`Brazo_Robotico_Recoleccion_IR_MPU6050`](04_Robotica_y_Movimiento/Brazo_Robotico_Recoleccion_IR_MPU6050/) | Plataforma móvil con brazo de cuatro servos que recoge objetos detectados por infrarrojo. |

## Plataformas y hardware

- **Placas:** Arduino Uno (la mayoría), Arduino Mega o equivalente con segundo puerto serie (iBus) y ESP32 (5 sketches).
- **Sensores:** LM35, DS18B20, DHT11, PT100, HC-SR04, LDR, FSR, celda de carga, sensores de presión y vibración, infrarrojos, MPU6050 y encoder.
- **Actuadores y drivers:** servomotores, motores DC con puentes H L298N y L9110, Adafruit Motor Shield, relés, TRIAC con detector de cruce por cero y tiras WS2812.
- **Comunicación:** puerto serie, I²C, SPI, RFID RC522, radio nRF24L01, WiFi del ESP32 y receptor FlySky (PWM e iBus).
- **Herramientas de apoyo:** MATLAB (identificación y control) y PLX-DAQ (captura de datos en Excel).

## Inicio rápido

1. Clona el repositorio:

   ```bash
   git clone https://github.com/Migue-tech/Arduino-Embedded-Projects.git
   ```

2. Instala el [IDE de Arduino](https://www.arduino.cc/en/software). Para los sketches de ESP32 añade el paquete de placas *esp32 by Espressif* desde el Gestor de tarjetas.
3. Abre el archivo `.ino` del sketch que te interese.
4. Instala las librerías indicadas en el README de su categoría (*Herramientas → Administrar bibliotecas*).
5. Arma el circuito según la sección **Conexiones**, selecciona la placa y el puerto, y carga el programa.
6. Si el sketch envía datos, abre el Monitor Serie a la velocidad configurada en el código.

## Estructura y convenciones

```text
Arduino-Embedded-Projects/
├── 01_Fundamentos/   (11 sketches)
├── 02_Sensores_y_Medicion/   (14 sketches)
├── 03_Comunicacion_y_Acceso/   (5 sketches)
├── 04_Robotica_y_Movimiento/   (12 sketches)
├── 05_Control_y_Plantas/   (20 sketches)
├── 06_ESP32_Procesamiento_Digital/   (4 sketches)
├── 07_Iluminacion_LED/   (3 sketches)
├── 08_Vehiculos_Radiocontrol/   (5 sketches)
│   ├── README.md          # documentación de cada sketch
│   └── <Sketch>/<Sketch>.ino
└── README.md
```

- Cada carpeta de sketch tiene el mismo nombre que su archivo `.ino`, como exige el IDE de Arduino.
- Los nombres describen la función del programa (`Planta_Nivel_PID`, `Peaje_RFID`) y no el nombre original de la práctica.
- El README de cada categoría documenta cada sketch con los mismos campos: *qué hace*, *para qué sirve*, *cómo funciona*, *placa*, *hardware*, *conexiones* y *librerías*.

## Librerías

| Librería | Usada en |
|---|---|
| LiquidCrystal_I2C | 9 sketches |
| DallasTemperature | 6 sketches |
| OneWire | 6 sketches |
| Servo | 6 sketches |
| Adafruit NeoPixel | 3 sketches |
| MPU6050 | 3 sketches |
| TimerOne | 3 sketches |
| DHT sensor library | 2 sketches |
| I2Cdev | 2 sketches |
| MFRC522 | 2 sketches |
| RF24 | 2 sketches |
| Adafruit MPU6050 | 1 sketch |
| Adafruit Motor Shield library | 1 sketch |
| Adafruit Unified Sensor | 1 sketch |
| IBusBM | 1 sketch |

## Estado y alcance

- Los valores de calibración (tiempos de giro, ganancias de controladores, ajustes de sensores) corresponden a los montajes físicos con los que se probaron y pueden requerir reajuste.
- Varios sketches son **trabajos en equipo** de la universidad; se indica en su descripción.
- `Motor_Posicion_Actuador` y `Prueba_Receptor_iBus_L9110` son **trabajo en curso**; su descripción detalla qué falta.
- La categoría `08_Vehiculos_Radiocontrol` contiene **versiones modificadas por mí** de ejemplos públicos de la comunidad, y así se indica en cada sketch. El resto del repositorio es de mi autoría.
- Por seguridad, la contraseña de la red WiFi en `Access_Point_ESP32` y los UID de tarjetas en `Peaje_RFID` se reemplazaron por marcadores; escribe los tuyos antes de cargarlos.

## Repositorios relacionados

- [Control-Avanzado-Motor-DC](https://github.com/Migue-tech/Control-Avanzado-Motor-DC): scripts de MATLAB que se usan con los sketches `Motor_*` de la categoría de control.
- [Control-Procesos-Plantas-PID](https://github.com/Migue-tech/Control-Procesos-Plantas-PID): análisis y diseño de los controladores de las plantas de temperatura y de nivel.
- [ProyectoCDIOIII](https://github.com/Migue-tech/ProyectoCDIOIII): aplicación del proyecto Reconexión que usa el firmware de la tira LED.

## Autor

**Miguel Angel Vargas Cobos** — [@Migue-tech](https://github.com/Migue-tech)
