# Control automático, plantas y adquisición de datos

Código de laboratorio para identificar y controlar procesos reales: motor DC con MATLAB, plantas de temperatura y de nivel de dos tanques, control de potencia con TRIAC y adquisición de datos por puerto serie.

## Contenido

- [Motor_ID_en_Linea_MATLAB](#motor_id_en_linea_matlab) — Mide voltaje y velocidad de un motor DC y los envía a MATLAB
- [Motor_ID_Fuera_de_Linea](#motor_id_fuera_de_linea) — Registra durante cinco minutos los datos de un motor para identificarlo fuera de línea
- [Motor_PID_desde_MATLAB](#motor_pid_desde_matlab) — Aplica al motor la señal de control calculada en MATLAB
- [Motor_Posicion_Actuador](#motor_posicion_actuador) — Esqueleto del actuador para el control de posición de un motor
- [Motor_Posicion_Encoder](#motor_posicion_encoder) — Cuenta los pulsos de un encoder y envía la posición por serie
- [Planta_Temperatura_On_Off](#planta_temperatura_on_off) — Control de temperatura todo o nada con resistencia calefactora y ventilador
- [Planta_Temperatura_PID](#planta_temperatura_pid) — Control PID de temperatura con un LM35
- [Control_Temperatura_Histeresis_LCD](#control_temperatura_histeresis_lcd) — Control de temperatura con zona muerta y LCD
- [Secado_de_Cacao_Control_Temperatura](#secado_de_cacao_control_temperatura) — Control de temperatura para el secado de cacao
- [Planta_Nivel_Identificacion](#planta_nivel_identificacion) — Identificación de una planta de nivel de dos tanques
- [Planta_Nivel_Proporcional](#planta_nivel_proporcional) — Control proporcional del nivel de un tanque
- [Planta_Nivel_PID](#planta_nivel_pid) — Control PID del nivel de un tanque
- [Planta_Nivel_PID_Filtrado](#planta_nivel_pid_filtrado) — Control PID del nivel con filtro de media móvil exponencial
- [Control_Bola_TRIAC_Proporcional](#control_bola_triac_proporcional) — Mantiene una bola suspendida a una altura con un soplador controlado por TRIAC
- [Control_Soplador_PI](#control_soplador_pi) — Controlador PI de distancia para un soplador regulado por TRIAC
- [Atenuador_TRIAC_Potenciometro](#atenuador_triac_potenciometro) — Regula la potencia de un soplador con un potenciómetro mediante control de fase
- [Adquisicion_Circuito_RC](#adquisicion_circuito_rc) — Registra la carga de un condensador en un circuito RC
- [DAQ_Voltaje_con_Pulso](#daq_voltaje_con_pulso) — Adquisición de voltaje durante un pulso de excitación
- [DAQ_PLX_DAQ](#daq_plx_daq) — Adquisición de voltaje en el formato de PLX-DAQ
- [Ecuacion_Diferencia_Segundo_Orden](#ecuacion_diferencia_segundo_orden) — Simula en tiempo real un sistema discreto de segundo orden

## Motor_ID_en_Linea_MATLAB

**Qué hace:** Mide voltaje y velocidad de un motor DC y los envía a MATLAB.

**Para qué sirve:** Toma de datos para identificar el modelo del motor en línea con MATLAB (Control Avanzado).

**Cómo funciona:** Cuenta los pulsos de un sensor con una interrupción en el pin 2 durante 300 s. Cada 400 ms calcula las RPM (2 pulsos por vuelta, 30 RPM por pulso) y envía por serie a 57600 baudios el tiempo, el voltaje del motor y las RPM separados por tabuladores.

**Placa:** Arduino Uno

**Hardware:** Motor DC con sensor de velocidad, Arduino

**Conexiones:** Voltaje del motor en A0; sensor de velocidad en el pin 2 (interrupción).

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Motor_ID_en_Linea_MATLAB/`](Motor_ID_en_Linea_MATLAB/)

---

## Motor_ID_Fuera_de_Linea

**Qué hace:** Registra durante cinco minutos los datos de un motor para identificarlo fuera de línea.

**Para qué sirve:** Obtener un conjunto de datos de entrada y salida para el System Identification Toolbox.

**Cómo funciona:** Misma medición que `Motor_ID_en_Linea_MATLAB` (voltaje y RPM durante 300 s), pero el muestreo se controla comparando `millis()` en cada vuelta del `loop`, lo que da un intervalo más regular.

**Placa:** Arduino Uno

**Hardware:** Motor DC con sensor de velocidad

**Conexiones:** Voltaje del motor en A0; sensor de velocidad en el pin 2 (interrupción).

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Motor_ID_Fuera_de_Linea/`](Motor_ID_Fuera_de_Linea/)

---

## Motor_PID_desde_MATLAB

**Qué hace:** Aplica al motor la señal de control calculada en MATLAB.

**Para qué sirve:** Cerrar el lazo: MATLAB calcula el PID y el Arduino ejecuta el actuador. Se usa junto con los scripts de MATLAB del repositorio Control-Avanzado-Motor-DC.

**Cómo funciona:** Lee por serie (57600 baudios) un valor entero por línea, lo limita a 0–255 y lo aplica como PWM al motor con sentido de giro fijo.

**Placa:** Arduino Uno

**Hardware:** Motor DC, puente H L298N

**Conexiones:** ENA en el pin 9 (PWM); IN3 en el 8; IN4 en el 7.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Motor_PID_desde_MATLAB/`](Motor_PID_desde_MATLAB/)

---

## Motor_Posicion_Actuador

**Qué hace:** Esqueleto del actuador para el control de posición de un motor.

**Para qué sirve:** Parte del proyecto de control de posición de Control Avanzado. Está en desarrollo: solo configura los pines y lee comandos por serie.

**Cómo funciona:** Declara los pines del puente H y lee líneas por el puerto serie a 57600 baudios; la aplicación del comando al motor no está implementada.

**Placa:** Arduino Uno

**Hardware:** Motor DC, puente H L298N

**Conexiones:** ENA en el pin 9 (PWM); IN3 en el 8; IN4 en el 7.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Motor_Posicion_Actuador/`](Motor_Posicion_Actuador/)

---

## Motor_Posicion_Encoder

**Qué hace:** Cuenta los pulsos de un encoder y envía la posición por serie.

**Para qué sirve:** Sensor de posición para el proyecto de control de posición.

**Cómo funciona:** Una interrupción por cambio de estado en el pin 2 incrementa un contador. Cada 50 ms envía el contador por serie a 57600 baudios.

**Placa:** Arduino Uno

**Hardware:** Motor con encoder

**Conexiones:** Canal A del encoder en el pin 2 (interrupción).

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Motor_Posicion_Encoder/`](Motor_Posicion_Encoder/)

---

## Planta_Temperatura_On_Off

**Qué hace:** Control de temperatura todo o nada con resistencia calefactora y ventilador.

**Para qué sirve:** Planta de temperatura de Control de Procesos y de Control Clásico.

**Cómo funciona:** Mide con un DS18B20 y envía tiempo y temperatura por serie. Busca mantener unos 35 °C con tres zonas: por debajo de 34,9 °C pone la resistencia en LOW y el ventilador en HIGH; entre 34,9 y 36 °C ambas salidas en LOW; por encima de 36 °C la resistencia en HIGH y el ventilador en LOW. Según el comentario del código, los relés trabajan con lógica invertida (LOW los activa).

**Placa:** Arduino Uno

**Hardware:** DS18B20, resistencia calefactora, ventilador, módulos de relé

**Conexiones:** DS18B20 en el pin 2; ventilador en el pin 9; resistencia en el pin 10.

**Librerías:** OneWire, DallasTemperature

**Código:** [`Planta_Temperatura_On_Off/`](Planta_Temperatura_On_Off/)

---

## Planta_Temperatura_PID

**Qué hace:** Control PID de temperatura con un LM35.

**Para qué sirve:** Mejora del control todo o nada: regula la potencia de forma continua.

**Cómo funciona:** Lee el LM35, calcula el error respecto de la referencia de 35 °C y un PID discreto con kp = 0,9, ki = 1 y kd = 0,5 (ΔT = 0,2 s). La señal de control se escala a un PWM de 50 a 255 que alimenta el actuador mediante un puente H.

**Placa:** Arduino Uno

**Hardware:** LM35, actuador de potencia con puente H, ventilador y resistencia

**Conexiones:** LM35 en A0; ENA en el pin 11; IN1 en el 5; IN2 en el 6; ventilador en el 9; resistencia en el 10.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Planta_Temperatura_PID/`](Planta_Temperatura_PID/)

---

## Control_Temperatura_Histeresis_LCD

**Qué hace:** Control de temperatura con zona muerta y LCD.

**Para qué sirve:** Proyecto de CDIO: mantener la temperatura dentro de un rango.

**Cómo funciona:** Mide con un DS18B20 y muestra la temperatura en un LCD de 16×2. Por debajo de 35 °C pone la resistencia en LOW y el ventilador en HIGH; entre 35 y 45 °C ambas en LOW; por encima de 45 °C la resistencia en HIGH y el ventilador en LOW (relés con lógica invertida).

**Placa:** Arduino Uno

**Hardware:** DS18B20, LCD 16×2 I²C (0x3F), resistencia calefactora, ventilador

**Conexiones:** DS18B20 en el pin 2; ventilador en el pin 9; resistencia en el pin 10.

**Librerías:** OneWire, DallasTemperature, LiquidCrystal_I2C

**Código:** [`Control_Temperatura_Histeresis_LCD/`](Control_Temperatura_Histeresis_LCD/)

---

## Secado_de_Cacao_Control_Temperatura

**Qué hace:** Control de temperatura para el secado de cacao.

**Para qué sirve:** Aplicación del control con zona muerta a un secador.

**Cómo funciona:** Usa la misma lógica de tres zonas (menos de 35 °C, de 35 a 45 °C y más de 45 °C) que `Control_Temperatura_Histeresis_LCD`.

**Placa:** Arduino Uno

**Hardware:** DS18B20, LCD 16×2 I²C (0x3F), resistencia calefactora, ventilador

**Conexiones:** DS18B20 en el pin 2; ventilador en el pin 9; resistencia en el pin 10.

**Librerías:** OneWire, DallasTemperature, LiquidCrystal_I2C

**Código:** [`Secado_de_Cacao_Control_Temperatura/`](Secado_de_Cacao_Control_Temperatura/)

---

## Planta_Nivel_Identificacion

**Qué hace:** Identificación de una planta de nivel de dos tanques.

**Para qué sirve:** Obtener la curva de reacción del nivel ante un escalón de la bomba (Control de Procesos).

**Cómo funciona:** Acciona la bomba a máxima velocidad durante 300 s y registra cada 100 ms el tiempo y la distancia medida por dos sensores ultrasónicos (uno por tanque), con un desfase de calibración para el segundo.

**Placa:** Arduino Uno

**Hardware:** Dos tanques, bomba, puente H, dos sensores HC-SR04

**Conexiones:** Bomba: IN3 en el pin 7, IN4 en el 8 y ENB en el 9. Tanque 1: TRIG 2 y ECHO 3. Tanque 2: TRIG 4 y ECHO 5.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Planta_Nivel_Identificacion/`](Planta_Nivel_Identificacion/)

---

## Planta_Nivel_Proporcional

**Qué hace:** Control proporcional del nivel de un tanque.

**Para qué sirve:** Primer lazo cerrado sobre la planta de nivel.

**Cómo funciona:** Mide el nivel con el ultrasonido, calcula el error respecto a una referencia de 7 cm y aplica una ganancia proporcional. El resultado se escala a un PWM de 0 a 255 para la bomba.

**Placa:** Arduino Uno

**Hardware:** Dos tanques, bomba, puente H, dos sensores HC-SR04

**Conexiones:** Bomba: IN3 en el pin 7, IN4 en el 8 y ENB en el 9. Tanque 1: TRIG 2 y ECHO 3. Tanque 2: TRIG 4 y ECHO 5.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Planta_Nivel_Proporcional/`](Planta_Nivel_Proporcional/)

---

## Planta_Nivel_PID

**Qué hace:** Control PID del nivel de un tanque.

**Para qué sirve:** Regular el nivel del segundo tanque con un PID sintonizado para la planta construida.

**Cómo funciona:** Calcula el nivel como la diferencia entre la distancia del sensor a la base del tanque (13 cm) y la medida. Aplica un PID discreto con referencia de 3 cm, Kp = 12, Ti = 50 s y T = 1 s, y envía por serie tiempo, nivel y error.

**Placa:** Arduino Uno

**Hardware:** Dos tanques, bomba, puente H, dos sensores HC-SR04

**Conexiones:** Bomba: IN3 en el pin 7, IN4 en el 8 y ENB en el 9. Tanque 1: TRIG 2 y ECHO 3. Tanque 2: TRIG 4 y ECHO 5.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Planta_Nivel_PID/`](Planta_Nivel_PID/)

---

## Planta_Nivel_PID_Filtrado

**Qué hace:** Control PID del nivel con filtro de media móvil exponencial.

**Para qué sirve:** Versión mejorada: filtra el ruido del sensor ultrasónico antes de calcular el PID.

**Cómo funciona:** Filtra la distancia con un EMA (α = 0,1), calcula el nivel y aplica un PID con Kp = 9,3237, Ki = Kp/40 y Kd = 7,5·Kp. Muestra por serie las magnitudes del lazo.

**Placa:** Arduino Uno

**Hardware:** Dos tanques, bomba, puente H, dos sensores HC-SR04

**Conexiones:** Bomba: IN3 en el pin 7, IN4 en el 8 y ENB en el 9. Tanque 1: TRIG 2 y ECHO 3. Tanque 2: TRIG 4 y ECHO 5.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Planta_Nivel_PID_Filtrado/`](Planta_Nivel_PID_Filtrado/)

---

## Control_Bola_TRIAC_Proporcional

**Qué hace:** Mantiene una bola suspendida a una altura con un soplador controlado por TRIAC.

**Para qué sirve:** Proyecto de Informática Industrial: levitación neumática con control proporcional.

**Cómo funciona:** Detecta el cruce por cero de la red y dispara el TRIAC con un retardo (ángulo de fase) generado con `TimerOne`. Mide la altura con un ultrasónico, calcula el error respecto a 70 cm y ajusta el retardo con una ganancia de 2 y un offset de 66.

**Placa:** Arduino Uno

**Hardware:** Soplador de CA, TRIAC con optoacoplador y detector de cruce por cero, HC-SR04

**Conexiones:** Disparo del TRIAC en el pin 3; cruce por cero en el pin 2 (INT0); TRIG en el pin 5 y ECHO en el 6.

**Librerías:** TimerOne

**Código:** [`Control_Bola_TRIAC_Proporcional/`](Control_Bola_TRIAC_Proporcional/)

---

## Control_Soplador_PI

**Qué hace:** Controlador PI de distancia para un soplador regulado por TRIAC.

**Para qué sirve:** Versión con acción integral del control de la bola.

**Cómo funciona:** Mide la distancia cada 50 ms, calcula un PI (Kp = 20, Ki = 0,8) hacia una referencia de 30 cm, limita el control a ±20 y lo mapea al retardo de disparo del TRIAC entre 50 y 83.

**Placa:** Arduino Uno

**Hardware:** Soplador de CA, TRIAC con optoacoplador y detector de cruce por cero, HC-SR04

**Conexiones:** TRIAC en el pin 3; cruce por cero en el pin 2 (INT0); TRIG en el pin 7 y ECHO en el 6.

**Librerías:** TimerOne

**Código:** [`Control_Soplador_PI/`](Control_Soplador_PI/)

---

## Atenuador_TRIAC_Potenciometro

**Qué hace:** Regula la potencia de un soplador con un potenciómetro mediante control de fase.

**Para qué sirve:** Prueba del control de fase antes de cerrar el lazo.

**Cómo funciona:** Convierte el valor del potenciómetro a un retardo de disparo entre 50 y 83 y lo aplica al TRIAC después de cada cruce por cero.

**Placa:** Arduino Uno

**Hardware:** Soplador de CA, TRIAC con optoacoplador MOC3021 y detector de cruce por cero, potenciómetro

**Conexiones:** TRIAC en el pin 3; cruce por cero en el pin 2 (INT0); potenciómetro en A0.

**Librerías:** TimerOne

**Código:** [`Atenuador_TRIAC_Potenciometro/`](Atenuador_TRIAC_Potenciometro/)

---

## Adquisicion_Circuito_RC

**Qué hace:** Registra la carga de un condensador en un circuito RC.

**Para qué sirve:** Obtener la curva de respuesta de un sistema de primer orden.

**Cómo funciona:** Pone en alto el pin que alimenta el circuito y, durante 2 s, mide el voltaje del condensador cada 10 ms. Envía por serie el tiempo y el voltaje separados por tabulador.

**Placa:** Arduino Uno

**Hardware:** Resistencia y condensador

**Conexiones:** Alimentación del circuito en el pin 9; voltaje del condensador en A0.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Adquisicion_Circuito_RC/`](Adquisicion_Circuito_RC/)

---

## DAQ_Voltaje_con_Pulso

**Qué hace:** Adquisición de voltaje durante un pulso de excitación.

**Para qué sirve:** Registrar la respuesta de un sistema ante un escalón.

**Cómo funciona:** Activa un pulso en el pin 9 y, durante 2 s, muestrea A0 cada 10 ms. Imprime el tiempo y el voltaje con tabuladores y luego detiene el programa.

**Placa:** Arduino Uno

**Hardware:** Sistema a identificar

**Conexiones:** Señal de excitación en el pin 9; medición en A0.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`DAQ_Voltaje_con_Pulso/`](DAQ_Voltaje_con_Pulso/)

---

## DAQ_PLX_DAQ

**Qué hace:** Adquisición de voltaje en el formato de PLX-DAQ.

**Para qué sirve:** Enviar datos directamente a una hoja de Excel.

**Cómo funciona:** Muestrea A0 cada 10 ms durante 2 s y escribe cada dato con el prefijo `DATA,TIME` que entiende el complemento PLX-DAQ.

**Placa:** Arduino Uno

**Hardware:** Señal analógica de 0 a 5 V

**Conexiones:** Medición en A0.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`DAQ_PLX_DAQ/`](DAQ_PLX_DAQ/)

---

## Ecuacion_Diferencia_Segundo_Orden

**Qué hace:** Simula en tiempo real un sistema discreto de segundo orden.

**Para qué sirve:** Laboratorio 3 de Control 1: comprobar la respuesta de un sistema a partir de su ecuación de diferencias.

**Cómo funciona:** Calcula `Y(k)` con coeficientes de la función de transferencia, desplaza las muestras anteriores y envía la salida por serie cada 200 ms. La entrada es un escalón unitario.

**Placa:** Arduino Uno

**Hardware:** Solo la placa y el computador

**Conexiones:** Sin conexiones externas.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Ecuacion_Diferencia_Segundo_Orden/`](Ecuacion_Diferencia_Segundo_Orden/)

---

[← Volver al índice general](../README.md)
