# Sensores y medición

Lectura y acondicionamiento de sensores de temperatura, distancia, luz, fuerza, presión, vibración y celda de carga, con visualización por monitor serie o LCD y acciones sencillas sobre actuadores.

## Contenido

- [Sensor_Temperatura_LM35](#sensor_temperatura_lm35) — Mide temperatura con un LM35 y la envía por serie
- [Termometro_LM35_con_LEDs](#termometro_lm35_con_leds) — Alarma de temperatura con dos LED y un pulsador de reconocimiento
- [Termometro_DHT11_LCD_Rele](#termometro_dht11_lcd_rele) — Termómetro con DHT11, LCD y control de un ventilador
- [Termometro_DS18B20_LCD](#termometro_ds18b20_lcd) — Termómetro digital con DS18B20 y LCD
- [Termometro_DS18B20_Rele](#termometro_ds18b20_rele) — Termostato simple con DS18B20, LCD y relé
- [Medicion_Temperatura_Multisensor](#medicion_temperatura_multisensor) — Compara cuatro sensores de temperatura al mismo tiempo
- [Distancia_Ultrasonido](#distancia_ultrasonido) — Mide distancia con un HC-SR04 y enciende un LED cerca de un objeto
- [Seguidor_de_Luz_LDR](#seguidor_de_luz_ldr) — Orienta un servomotor hacia la luz con dos LDR
- [Sensor_de_Fuerza_FSR](#sensor_de_fuerza_fsr) — Indicador de fuerza con LED progresivos
- [Sensor_de_Presion](#sensor_de_presion) — Detecta presión y enciende un LED
- [Sensor_de_Vibracion](#sensor_de_vibracion) — Detecta vibraciones y las señala con un LED
- [Celda_de_Carga_Lectura](#celda_de_carga_lectura) — Registra el voltaje de salida de una celda de carga
- [Monitor_Temperatura_LCD](#monitor_temperatura_lcd) — Monitor de temperatura con LCD y tabla de las últimas cinco muestras
- [Puerta_Automatica_Servo](#puerta_automatica_servo) — Abre y cierra una puerta con un servomotor de rotación continua según un sensor

## Sensor_Temperatura_LM35

**Qué hace:** Mide temperatura con un LM35 y la envía por serie.

**Para qué sirve:** Termómetro básico con sensor analógico.

**Cómo funciona:** Lee A0 y convierte con `T = lectura × 500 / 1024` (10 mV/°C con referencia de 5 V). Los comentarios del código comparan tres variantes de la fórmula.

**Placa:** Arduino Uno

**Hardware:** Sensor LM35

**Conexiones:** LM35 en A0.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Sensor_Temperatura_LM35/`](Sensor_Temperatura_LM35/)

---

## Termometro_LM35_con_LEDs

**Qué hace:** Alarma de temperatura con dos LED y un pulsador de reconocimiento.

**Para qué sirve:** Avisar visualmente cuando la temperatura sube.

**Cómo funciona:** Con 30 °C o más enciende el LED 1. Al llegar a 40 °C activa una alarma que alterna los dos LED cada 200 ms hasta que se presiona el pulsador.

**Placa:** Arduino Uno

**Hardware:** LM35, dos LED, pulsador

**Conexiones:** LM35 en A0; pulsador en el pin 2; LED en los pines 9 y 10.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Termometro_LM35_con_LEDs/`](Termometro_LM35_con_LEDs/)

---

## Termometro_DHT11_LCD_Rele

**Qué hace:** Termómetro con DHT11, LCD y control de un ventilador.

**Para qué sirve:** Mostrar la temperatura y accionar un ventilador por relé.

**Cómo funciona:** Lee la temperatura con el DHT11, la muestra en el LCD cada segundo y, si llega a 30 °C o más, activa la salida del ventilador.

**Placa:** Arduino Uno

**Hardware:** Sensor DHT11, LCD 16×2 I²C (0x27), módulo de relé, ventilador

**Conexiones:** DHT11 en el pin 2; relé en el pin 10; LCD en SDA/SCL.

**Librerías:** DHT sensor library, LiquidCrystal_I2C

**Código:** [`Termometro_DHT11_LCD_Rele/`](Termometro_DHT11_LCD_Rele/)

---

## Termometro_DS18B20_LCD

**Qué hace:** Termómetro digital con DS18B20 y LCD.

**Para qué sirve:** Medir temperatura con un sensor digital de bus 1-Wire.

**Cómo funciona:** Solicita la temperatura al DS18B20 con `DallasTemperature`, la imprime por serie y la muestra en el LCD.

**Placa:** Arduino Uno

**Hardware:** Sensor DS18B20 con resistencia pull-up de 4,7 kΩ, LCD 16×2 I²C (0x27)

**Conexiones:** DS18B20 en el pin 2 (OneWire); LCD en SDA/SCL.

**Librerías:** OneWire, DallasTemperature, LiquidCrystal_I2C

**Código:** [`Termometro_DS18B20_LCD/`](Termometro_DS18B20_LCD/)

---

## Termometro_DS18B20_Rele

**Qué hace:** Termostato simple con DS18B20, LCD y relé.

**Para qué sirve:** Activar una carga cuando la temperatura alcanza un umbral.

**Cómo funciona:** Muestra la temperatura en el LCD y en el monitor serie. Con 30 °C o más pone en LOW el pin del relé; por debajo lo deja en HIGH (módulo de relé activo en nivel bajo).

**Placa:** Arduino Uno

**Hardware:** DS18B20, LCD 16×2 I²C (0x27), módulo de relé

**Conexiones:** DS18B20 en el pin 2; relé en el pin 10; LCD en SDA/SCL.

**Librerías:** OneWire, DallasTemperature, LiquidCrystal_I2C

**Código:** [`Termometro_DS18B20_Rele/`](Termometro_DS18B20_Rele/)

---

## Medicion_Temperatura_Multisensor

**Qué hace:** Compara cuatro sensores de temperatura al mismo tiempo.

**Para qué sirve:** Práctica de Instrumentación: contrastar el voltaje y la temperatura de un LM35, un PT100 acondicionado, un DHT11 y un DS18B20. Desarrollado en equipo con dos compañeros.

**Cómo funciona:** Cada 500 ms lee los cuatro sensores y envía una tabla con tabuladores por el puerto serie. En el LM35 divide entre la ganancia del acondicionamiento y en el PT100 aplica una recta de calibración (`T = 59,59·V − 20,09`).

**Placa:** Arduino Uno

**Hardware:** LM35, PT100 con acondicionamiento, DHT11, DS18B20

**Conexiones:** LM35 en A0; PT100 en A1; DHT11 en el pin 5; DS18B20 en el pin 2.

**Librerías:** OneWire, DallasTemperature, DHT sensor library

**Código:** [`Medicion_Temperatura_Multisensor/`](Medicion_Temperatura_Multisensor/)

---

## Distancia_Ultrasonido

**Qué hace:** Mide distancia con un HC-SR04 y enciende un LED cerca de un objeto.

**Para qué sirve:** Detección de proximidad.

**Cómo funciona:** Genera el pulso de disparo, mide la duración del eco con `pulseIn` y calcula `distancia = tiempo / 58,2` en cm. El LED se enciende con 30 cm o menos.

**Placa:** Arduino Uno

**Hardware:** Sensor ultrasónico HC-SR04, LED

**Conexiones:** TRIG en el pin 2; ECHO en el pin 3; LED en el pin 10.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Distancia_Ultrasonido/`](Distancia_Ultrasonido/)

---

## Seguidor_de_Luz_LDR

**Qué hace:** Orienta un servomotor hacia la luz con dos LDR.

**Para qué sirve:** Práctica de Instrumentación: seguidor de luz de un eje.

**Cómo funciona:** Compara dos fotorresistencias. Si la diferencia supera ±50 cuentas del ADC mueve el servo 2° hacia el lado con más luz, entre 0° y 180°.

**Placa:** Arduino Uno

**Hardware:** Dos LDR con divisores de tensión, servomotor

**Conexiones:** LDR izquierdo en A0; LDR derecho en A1; servo en el pin 9.

**Librerías:** Servo

**Código:** [`Seguidor_de_Luz_LDR/`](Seguidor_de_Luz_LDR/)

---

## Sensor_de_Fuerza_FSR

**Qué hace:** Indicador de fuerza con LED progresivos.

**Para qué sirve:** Práctica de Instrumentación con un sensor resistivo de fuerza.

**Cómo funciona:** Lee el FSR, mapea el valor de 0–1000 a la cantidad de LED que deben encenderse y los activa de forma progresiva. Nota: el código declara `numLEDs = 4` pero solo define tres pines, por lo que el cuarto nivel no tiene LED asociado.

**Placa:** Arduino Uno

**Hardware:** Sensor de fuerza FSR, LED

**Conexiones:** FSR en A0; LED en los pines 4, 5 y 6.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Sensor_de_Fuerza_FSR/`](Sensor_de_Fuerza_FSR/)

---

## Sensor_de_Presion

**Qué hace:** Detecta presión y enciende un LED.

**Para qué sirve:** Práctica de Instrumentación con un sensor de presión analógico.

**Cómo funciona:** Imprime la lectura por serie y enciende el LED cuando supera 350 cuentas del ADC.

**Placa:** Arduino Uno

**Hardware:** Sensor de presión analógico, LED

**Conexiones:** Sensor en A0; LED en el pin 10.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Sensor_de_Presion/`](Sensor_de_Presion/)

---

## Sensor_de_Vibracion

**Qué hace:** Detecta vibraciones y las señala con un LED.

**Para qué sirve:** Alarma sencilla por vibración.

**Cómo funciona:** Cuando la lectura analógica baja de 1000 enciende el LED y escribe "Vibracion Detectada" por serie.

**Placa:** Arduino Uno

**Hardware:** Sensor de vibración analógico, LED

**Conexiones:** Sensor en A0; LED en el pin 10.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Sensor_de_Vibracion/`](Sensor_de_Vibracion/)

---

## Celda_de_Carga_Lectura

**Qué hace:** Registra el voltaje de salida de una celda de carga.

**Para qué sirve:** Toma de datos para calibrar el sistema de pesaje frente al peso aplicado.

**Cómo funciona:** Convierte la lectura de A0 a voltios (0–5 V) y la envía por serie cada 10 s, tiempo que se deja para cambiar el peso entre muestras.

**Placa:** Arduino Uno

**Hardware:** Celda de carga con módulo de acondicionamiento

**Conexiones:** Salida del acondicionador en A0.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Celda_de_Carga_Lectura/`](Celda_de_Carga_Lectura/)

---

## Monitor_Temperatura_LCD

**Qué hace:** Monitor de temperatura con LCD y tabla de las últimas cinco muestras.

**Para qué sirve:** Proyecto final de Lógica de Programación; muestra el uso de una función propia separada en `sensar.cpp` y `sensar.h`.

**Cómo funciona:** La función `sens()` lee el LM35 y actualiza la variable global `temp`. El programa muestra la temperatura actual y una tabla con cinco lecturas consecutivas en un LCD de 20×4, y las imprime por serie.

**Placa:** Arduino Uno

**Hardware:** LM35, LCD 20×4 I²C (0x27)

**Conexiones:** LM35 en A0; LCD en SDA/SCL.

**Librerías:** LiquidCrystal_I2C

**Código:** [`Monitor_Temperatura_LCD/`](Monitor_Temperatura_LCD/)

---

## Puerta_Automatica_Servo

**Qué hace:** Abre y cierra una puerta con un servomotor de rotación continua según un sensor.

**Para qué sirve:** Automatizar una puerta a partir de la señal de un sensor analógico.

**Cómo funciona:** Convierte la lectura de A0 a voltios. Si supera 2 V, gira el servo en un sentido durante 0,9 s, se detiene un segundo y gira en sentido contrario 0,88 s para cerrar. En caso contrario mantiene el servo detenido (90°).

**Placa:** Arduino Uno

**Hardware:** Sensor analógico, servomotor de rotación continua

**Conexiones:** Sensor en A0; servo en el pin 9.

**Librerías:** Servo

**Código:** [`Puerta_Automatica_Servo/`](Puerta_Automatica_Servo/)

---

[← Volver al índice general](../README.md)
