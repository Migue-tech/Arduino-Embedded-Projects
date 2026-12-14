# Códigos Arduino

Colección de sketches de Arduino y ESP32 desarrollados por **Miguel Angel Vargas Cobos** durante su formación en Ingeniería Electrónica: electrónica básica, instrumentación, robótica, control automático de procesos, comunicaciones y procesamiento digital de señales.

Cada carpeta contiene un sketch listo para abrir con el IDE de Arduino (la carpeta y el archivo `.ino` tienen el mismo nombre). Cada categoría tiene un README que explica, sketch por sketch, qué hace, para qué sirve, cómo funciona, qué hardware usa y a qué pines se conecta.

Total: **74 sketches** en 8 categorías.

## Índice

| Categoría | Sketches | Contenido |
|---|---|---|
| [Fundamentos de electrónica digital y analógica](01_Fundamentos/README.md) | 11 | Ejercicios básicos de entradas y salidas: LED, pulsadores, potenciómetros, comunicación serie, interrupciones, pantallas y multiplexación. |
| [Sensores y medición](02_Sensores_y_Medicion/README.md) | 14 | Lectura y acondicionamiento de sensores de temperatura, distancia, luz, fuerza, presión, vibración y celda de carga, con visualización por monitor serie o LCD y acciones sencillas sobre actuadores. |
| [Comunicación inalámbrica y control de acceso](03_Comunicacion_y_Acceso/README.md) | 5 | Sistemas con tarjetas RFID (peaje con saldo), enlace de radio nRF24L01 entre dos placas y un punto de acceso WiFi con ESP32. |
| [Robótica y movimiento](04_Robotica_y_Movimiento/README.md) | 12 | Robots móviles con puente H, seguidor de línea, detección de obstáculos y polvo, giro con giroscopio y un brazo robótico con servomotores, junto con pruebas básicas de motores. |
| [Control automático, plantas y adquisición de datos](05_Control_y_Plantas/README.md) | 20 | Código de laboratorio para identificar y controlar procesos reales: motor DC con MATLAB, plantas de temperatura y de nivel de dos tanques, control de potencia con TRIAC y adquisición de datos por puerto serie. |
| [ESP32 y procesamiento digital de señales](06_ESP32_Procesamiento_Digital/README.md) | 4 | Generación y filtrado de señales en tiempo real con el ESP32: temporizador por hardware, ADC, DAC y ecuaciones de diferencia. |
| [Iluminación LED (proyecto Reconexión)](07_Iluminacion_LED/README.md) | 3 | Firmware de la tira LED WS2812 del proyecto Reconexión (CDIO III). |
| [Vehículos con radiocontrol (versiones modificadas)](08_Vehiculos_Radiocontrol/README.md) | 5 | Carros controlados con un radiocontrol FlySky mediante señal PWM (`pulseIn`) o protocolo iBus. |

## Estructura del repositorio

```text
Codigos-Arduino/
├── 01_Fundamentos/
│   ├── README.md
│   └── <Sketch>/<Sketch>.ino
├── 02_Sensores_y_Medicion/
│   ├── README.md
│   └── <Sketch>/<Sketch>.ino
├── 03_Comunicacion_y_Acceso/
│   ├── README.md
│   └── <Sketch>/<Sketch>.ino
├── 04_Robotica_y_Movimiento/
│   ├── README.md
│   └── <Sketch>/<Sketch>.ino
├── 05_Control_y_Plantas/
│   ├── README.md
│   └── <Sketch>/<Sketch>.ino
├── 06_ESP32_Procesamiento_Digital/
│   ├── README.md
│   └── <Sketch>/<Sketch>.ino
├── 07_Iluminacion_LED/
│   ├── README.md
│   └── <Sketch>/<Sketch>.ino
├── 08_Vehiculos_Radiocontrol/
│   ├── README.md
│   └── <Sketch>/<Sketch>.ino
└── README.md
```

## Cómo usar un sketch

1. Instala el [IDE de Arduino](https://www.arduino.cc/en/software). Para los sketches de ESP32 añade además el paquete de placas *esp32 by Espressif* desde el Gestor de tarjetas.
2. Abre el archivo `.ino` de la carpeta del sketch.
3. Instala las librerías que figuran en el README de su categoría (menú *Herramientas → Administrar bibliotecas*).
4. Selecciona la placa y el puerto, conecta el circuito según la sección **Conexiones** y carga el programa.
5. Abre el Monitor Serie a la velocidad indicada en el código cuando el sketch envíe datos.

## Librerías utilizadas

| Librería | Sketches que la usan |
|---|---|
| LiquidCrystal_I2C | 9 |
| DallasTemperature | 6 |
| OneWire | 6 |
| Servo | 6 |
| Adafruit NeoPixel | 3 |
| MPU6050 | 3 |
| TimerOne | 3 |
| DHT sensor library | 2 |
| I2Cdev | 2 |
| MFRC522 | 2 |
| RF24 | 2 |
| Adafruit MPU6050 | 1 |
| Adafruit Motor Shield library | 1 |
| Adafruit Unified Sensor | 1 |
| IBusBM | 1 |

## Notas

- Algunos sketches pertenecen a **trabajos en equipo** de la universidad; se indica en su descripción cuando es el caso.
- Los valores de calibración (tiempos de giro, ganancias de controladores, ajustes de sensores) corresponden a los montajes físicos con los que se probaron y pueden requerir reajuste.
- Algunos sketches son **trabajo en curso** o pruebas intermedias; su descripción lo indica.
- Se sustituyeron por marcadores datos sensibles: la contraseña de la red WiFi en `Access_Point_ESP32` y los UID de las tarjetas RFID en `Peaje_RFID`. Debes escribir los tuyos antes de cargarlos.
- Los sketches propios están en las categorías 01 a 07. La categoría 08 contiene **versiones modificadas por mí** de ejemplos públicos de la comunidad, y así se indica en cada una. Los demás programas de terceros usados como referencia no se publican aquí.

## Proyectos relacionados

- [Control-Avanzado-Motor-DC](https://github.com/Migue-tech/Control-Avanzado-Motor-DC): scripts de MATLAB que se usan con los sketches `Motor_*` de la categoría de control.
- [Control-Procesos-Plantas-PID](https://github.com/Migue-tech/Control-Procesos-Plantas-PID): análisis y diseño de los controladores de las plantas de temperatura y de nivel.
- [ProyectoCDIOIII](https://github.com/Migue-tech/ProyectoCDIOIII): aplicación del proyecto Reconexión que usa el firmware de la tira LED.

## Autor

**Miguel Angel Vargas Cobos** — [@Migue-tech](https://github.com/Migue-tech)
