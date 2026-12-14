# Robótica y movimiento

Robots móviles con puente H, seguidor de línea, detección de obstáculos y polvo, giro con giroscopio y un brazo robótico con servomotores, junto con pruebas básicas de motores.

## Contenido

- [Robot_Recorridos_Programados](#robot_recorridos_programados) — Robot de dos ruedas que ejecuta recorridos por tiempo
- [Robot_Avance_con_Giros](#robot_avance_con_giros) — Robot que avanza durante tiempos crecientes y gira entre tramos
- [Robot_Recolector_de_Polvo](#robot_recolector_de_polvo) — Robot aspirador que detecta polvo y esquiva obstáculos
- [Robot_Seguidor_de_Linea_y_Obstaculos](#robot_seguidor_de_linea_y_obstaculos) — Robot seguidor de línea que además esquiva obstáculos
- [Robot_Giro_con_MPU6050](#robot_giro_con_mpu6050) — Robot que corrige su giro con la información de un MPU6050
- [Brazo_Robotico_Control_Distancia](#brazo_robotico_control_distancia) — Plataforma móvil con brazo de cuatro servos que se posiciona a una distancia indicada
- [Brazo_Robotico_Recoleccion_IR_MPU6050](#brazo_robotico_recoleccion_ir_mpu6050) — Brazo robótico que se detiene al detectar un objeto con infrarrojo y lo recoge
- [Brazo_Robotico_Servos_Prueba](#brazo_robotico_servos_prueba) — Prueba de movimiento de los cuatro servos del brazo
- [Prueba_Motores_L298N](#prueba_motores_l298n) — Prueba de dos motores con puente H L298N
- [Motores_L9110_Velocidad](#motores_l9110_velocidad) — Cambia la velocidad de un motor con un driver L9110
- [Motor_Velocidad_Aleatoria_L298N](#motor_velocidad_aleatoria_l298n) — Mueve un motor con velocidad y duración aleatorias
- [Detector_IR_Obstaculo](#detector_ir_obstaculo) — Detecta objetos con un sensor infrarrojo digital

## Robot_Recorridos_Programados

**Qué hace:** Robot de dos ruedas que ejecuta recorridos por tiempo.

**Para qué sirve:** Retos de Lógica de Programación: llevar el robot por trayectorias definidas (puntos 1 a 4 de la guía).

**Cómo funciona:** Define las funciones `adelante`, `atras`, `giroder` y `detenerse` sobre un puente H L298N. En `loop` se deja descomentado el recorrido del punto a probar; cada uno combina avances y giros con tiempos calibrados.

**Placa:** Arduino Uno

**Hardware:** Chasis de dos motores DC, puente H L298N

**Conexiones:** IN1 a IN4 en los pines 9, 8, 7 y 6; ENA en el 10 y ENB en el 11 (PWM).

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Robot_Recorridos_Programados/`](Robot_Recorridos_Programados/)

---

## Robot_Avance_con_Giros

**Qué hace:** Robot que avanza durante tiempos crecientes y gira entre tramos.

**Para qué sirve:** Puntos 4 y 5 de un reto de movimiento con el robot de dos ruedas.

**Cómo funciona:** Repite un ciclo en el que avanza, se detiene, gira y se detiene de nuevo, aumentando 100 ms el tiempo de avance (desde 200 ms) en cada vuelta. Las velocidades de las ruedas (145 y 155) compensan la diferencia entre motores.

**Placa:** Arduino Uno

**Hardware:** Chasis de dos motores DC, puente H L298N

**Conexiones:** IN1 a IN4 en los pines 9, 8, 7 y 6; ENA en el 10 y ENB en el 11 (PWM).

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Robot_Avance_con_Giros/`](Robot_Avance_con_Giros/)

---

## Robot_Recolector_de_Polvo

**Qué hace:** Robot aspirador que detecta polvo y esquiva obstáculos.

**Para qué sirve:** Proyecto de robot de limpieza.

**Cómo funciona:** Un sensor de polvo activa la aspiradora mediante un relé. Dos sensores infrarrojos frontales generan interrupciones al detectar un obstáculo; el robot entonces gira durante un tiempo aleatorio antes de seguir avanzando.

**Placa:** Arduino Uno

**Hardware:** Chasis de dos motores DC, puente H L298N, sensor de polvo, módulo de relé, dos sensores infrarrojos

**Conexiones:** Motores: IN1 a IN4 en los pines 5, 6, 7 y 8; ENA en el 10 y ENB en el 11. Sensor de polvo en el 4; relé en el 9; infrarrojos en los pines 2 y 3 (interrupciones).

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Robot_Recolector_de_Polvo/`](Robot_Recolector_de_Polvo/)

---

## Robot_Seguidor_de_Linea_y_Obstaculos

**Qué hace:** Robot seguidor de línea que además esquiva obstáculos.

**Para qué sirve:** Reto de seguimiento de línea con detección de objetos.

**Cómo funciona:** Dos sensores infrarrojos detectan la línea y corrigen el rumbo con giros. Un sensor ultrasónico mide la distancia al frente; si es de 6 cm o menos ejecuta una maniobra de rodeo y suena un zumbador. El código incluye varios retos comentados.

**Placa:** Arduino Uno

**Hardware:** Chasis de dos motores DC, puente H L298N, dos sensores infrarrojos, HC-SR04, zumbador

**Conexiones:** Motores: IN1 a IN4 en los pines 9, 8, 7 y 6; ENA en el 10 y ENB en el 11. Infrarrojos en los pines 4 y 5; TRIG en el 2 y ECHO en el 3; zumbador en el 12.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Robot_Seguidor_de_Linea_y_Obstaculos/`](Robot_Seguidor_de_Linea_y_Obstaculos/)

---

## Robot_Giro_con_MPU6050

**Qué hace:** Robot que corrige su giro con la información de un MPU6050.

**Para qué sirve:** Prueba para usar el giroscopio como referencia de orientación.

**Cómo funciona:** Avanza 5 s, se detiene, lee el giroscopio del MPU6050, calcula un ángulo con `atan2` y gira a la derecha mientras no alcance π/2.

**Placa:** Arduino Uno

**Hardware:** Chasis de dos motores DC, puente H L298N, MPU6050

**Conexiones:** Motores: IN1 a IN4 en los pines 9, 8, 7 y 6; ENA en el 10 y ENB en el 11; MPU6050 en SDA/SCL.

**Librerías:** MPU6050 (Jeff Rowberg), Wire

**Código:** [`Robot_Giro_con_MPU6050/`](Robot_Giro_con_MPU6050/)

---

## Brazo_Robotico_Control_Distancia

**Qué hace:** Plataforma móvil con brazo de cuatro servos que se posiciona a una distancia indicada.

**Para qué sirve:** Proyecto de brazo robótico: acercar la plataforma al objeto antes de manipularlo.

**Cómo funciona:** Recibe por serie la distancia deseada, mide con el ultrasonido y mueve la plataforma hacia adelante o atrás hasta quedar a ±1 cm. Los servos del brazo arrancan en una posición inicial conocida.

**Placa:** Arduino Uno

**Hardware:** Brazo con cuatro servos (base, dos articulaciones y pinza), plataforma con motor y puente H, HC-SR04

**Conexiones:** Servos en los pines 3, 5, 6 y 9; plataforma en el pin 10 y A0; TRIG en el 2 y ECHO en el 3.

**Librerías:** Servo, MPU6050, I2Cdev, Wire

**Código:** [`Brazo_Robotico_Control_Distancia/`](Brazo_Robotico_Control_Distancia/)

---

## Brazo_Robotico_Recoleccion_IR_MPU6050

**Qué hace:** Brazo robótico que se detiene al detectar un objeto con infrarrojo y lo recoge.

**Para qué sirve:** Segunda versión del proyecto del brazo, con sensor infrarrojo y giroscopio.

**Cómo funciona:** La plataforma avanza hasta que el sensor infrarrojo detecta el objeto; entonces se detiene y ejecuta la secuencia de toma con los servos. Imprime la rotación medida por el MPU6050.

**Placa:** Arduino Uno

**Hardware:** Brazo con cuatro servos, plataforma con motor y puente H, sensor infrarrojo, HC-SR04, MPU6050

**Conexiones:** Servos en los pines 7, 5, 6 y 9; infrarrojo en el pin 4; plataforma en el pin 10 y A0; TRIG en el 2 y ECHO en el 3.

**Librerías:** Servo, Adafruit MPU6050, Adafruit Unified Sensor, MPU6050, I2Cdev

**Código:** [`Brazo_Robotico_Recoleccion_IR_MPU6050/`](Brazo_Robotico_Recoleccion_IR_MPU6050/)

---

## Brazo_Robotico_Servos_Prueba

**Qué hace:** Prueba de movimiento de los cuatro servos del brazo.

**Para qué sirve:** Verificar el montaje y los límites mecánicos del brazo.

**Cómo funciona:** Lleva cada servo a su posición inicial (base al centro, articulaciones verticales, pinza cerrada) y ejecuta una secuencia básica con la pinza abierta y cerrada.

**Placa:** Arduino Uno

**Hardware:** Brazo con cuatro servomotores

**Conexiones:** Servos en los pines 3, 5, 6 y 9.

**Librerías:** Servo

**Código:** [`Brazo_Robotico_Servos_Prueba/`](Brazo_Robotico_Servos_Prueba/)

---

## Prueba_Motores_L298N

**Qué hace:** Prueba de dos motores con puente H L298N.

**Para qué sirve:** Comprobar el cableado y el sentido de giro del robot.

**Cómo funciona:** Define las funciones de movimiento con `analogWrite` y mantiene el robot avanzando a máxima velocidad durante cinco minutos.

**Placa:** Arduino Uno

**Hardware:** Dos motores DC, puente H L298N

**Conexiones:** IN1 a IN4 en los pines 5, 6, 7 y 8; ENA en el 10 y ENB en el 9.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Prueba_Motores_L298N/`](Prueba_Motores_L298N/)

---

## Motores_L9110_Velocidad

**Qué hace:** Cambia la velocidad de un motor con un driver L9110.

**Para qué sirve:** Prueba del driver L9110 con PWM.

**Cómo funciona:** Aumenta la velocidad en pasos de 51 (20 %) cada dos segundos y vuelve a empezar al superar 255.

**Placa:** Arduino Uno

**Hardware:** Motor DC, driver L9110

**Conexiones:** Entradas del driver en los pines 3 y 5 (PWM).

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Motores_L9110_Velocidad/`](Motores_L9110_Velocidad/)

---

## Motor_Velocidad_Aleatoria_L298N

**Qué hace:** Mueve un motor con velocidad y duración aleatorias.

**Para qué sirve:** Generar excitaciones aleatorias para identificar el modelo de un motor.

**Cómo funciona:** Fija el sentido de giro y, en cada ciclo, elige una velocidad PWM aleatoria (0–255) y la mantiene un tiempo aleatorio de 1 a 5 segundos.

**Placa:** Arduino Uno

**Hardware:** Motor DC, puente H L298N

**Conexiones:** ENA en el pin 9 (PWM); IN3 en el 8; IN4 en el 7.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Motor_Velocidad_Aleatoria_L298N/`](Motor_Velocidad_Aleatoria_L298N/)

---

## Detector_IR_Obstaculo

**Qué hace:** Detecta objetos con un sensor infrarrojo digital.

**Para qué sirve:** Proyecto de Informática Industrial: señal de presencia de un objeto.

**Cómo funciona:** Lee el sensor cada 200 ms y escribe por serie "¡Objeto detectado!" cuando la salida está en LOW. Deja preparadas dos salidas (pines 8 y 9) para mover un motor en ambos sentidos.

**Placa:** Arduino Uno

**Hardware:** Sensor infrarrojo digital

**Conexiones:** Sensor en el pin 2; salidas en los pines 8 y 9.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Detector_IR_Obstaculo/`](Detector_IR_Obstaculo/)

---

[← Volver al índice general](../README.md)
