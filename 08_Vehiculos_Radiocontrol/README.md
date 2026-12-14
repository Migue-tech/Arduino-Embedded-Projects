# Vehículos con radiocontrol (versiones modificadas)

Carros controlados con un radiocontrol FlySky mediante señal PWM (`pulseIn`) o protocolo iBus. **Son versiones modificadas por mí a partir de ejemplos públicos de la comunidad**: adapté los pines, los drivers de motor (Adafruit Motor Shield, L9110 y L298N), los rangos del control y la lógica de movimiento a mi montaje.

## Contenido

- [Carro_RC_Motor_Shield_FlySky](#carro_rc_motor_shield_flysky) — Carro de cuatro motores controlado por radiocontrol FlySky con Adafruit Motor Shield
- [Carro_RC_L9110_PWM_FlySky](#carro_rc_l9110_pwm_flysky) — Carro de dos motores con driver L9110 controlado por la señal PWM del receptor FlySky
- [Carro_RC_L9110_iBus](#carro_rc_l9110_ibus) — Carro con driver L9110 controlado por el protocolo iBus del receptor FlySky
- [Prueba_Receptor_iBus_L9110](#prueba_receptor_ibus_l9110) — Prueba (trabajo en curso) de lectura iBus propia para el carro con L9110
- [Prueba_Carro_RC_L298N](#prueba_carro_rc_l298n) — Prueba de un carro con puente H L298N controlado con dos canales del radiocontrol

## Carro_RC_Motor_Shield_FlySky

**Qué hace:** Carro de cuatro motores controlado por radiocontrol FlySky con Adafruit Motor Shield.

**Para qué sirve:** Manejar un carro desde un radiocontrol: acelerador y dirección en canales separados.

**Cómo funciona:** Mide con `pulseIn` el ancho de pulso del canal de aceleración (pin 9) y del de dirección (pin 10). Una zona neutra (1420–1500 µs) mantiene los motores detenidos; fuera de ella mapea el pulso (hasta 1870 µs adelante o 1050 µs atrás) a una velocidad de 140 a 255, para evitar que los motores se calen sin moverse. Combina aceleración y dirección para avanzar, retroceder y girar a derecha o izquierda con los cuatro motores del shield.

**Placa:** Arduino Uno

**Hardware:** Radiocontrol FlySky con receptor, Adafruit Motor Shield (V1), cuatro motores DC

**Conexiones:** Canal de aceleración en el pin 9; canal de dirección en el pin 10; motores en M1 a M4 del shield.

**Origen:** Versión modificada por mí a partir de un ejemplo público de la comunidad. Los cambios son la adaptación a mi hardware (pines, driver y rangos del radiocontrol) y la lógica de movimiento; la estructura general proviene del ejemplo original.

**Librerías:** Adafruit Motor Shield library (AFMotor)

**Código:** [`Carro_RC_Motor_Shield_FlySky/`](Carro_RC_Motor_Shield_FlySky/)

---

## Carro_RC_L9110_PWM_FlySky

**Qué hace:** Carro de dos motores con driver L9110 controlado por la señal PWM del receptor FlySky.

**Para qué sirve:** Versión del carro anterior sin shield, con un driver L9110 más pequeño.

**Cómo funciona:** Lee con `pulseIn` los canales de aceleración y dirección y los convierte en velocidades de 140 a 255. Cada motor se maneja con dos entradas del L9110 (una por sentido) mediante `analogWrite`, para avanzar, retroceder y girar combinando los sentidos de ambos motores.

**Placa:** Arduino Uno

**Hardware:** Radiocontrol FlySky con receptor, driver L9110 de dos canales, dos motores DC

**Conexiones:** Canal de aceleración en el pin 9; canal de dirección en el pin 10; motor A en los pines 3 y 5; motor B en los pines 6 y 11.

**Origen:** Versión modificada por mí a partir de un ejemplo público de la comunidad. Los cambios son la adaptación a mi hardware (pines, driver y rangos del radiocontrol) y la lógica de movimiento; la estructura general proviene del ejemplo original.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Carro_RC_L9110_PWM_FlySky/`](Carro_RC_L9110_PWM_FlySky/)

---

## Carro_RC_L9110_iBus

**Qué hace:** Carro con driver L9110 controlado por el protocolo iBus del receptor FlySky.

**Para qué sirve:** Usar un solo cable de datos (iBus) en lugar de un cable por canal, con lectura digital más estable que `pulseIn`.

**Cómo funciona:** La librería IBusBM lee los canales por el puerto serie `Serial1`. Los canales 2 y 4 se convierten a un rango de −100 a 100 y, según su signo, el carro se detiene, avanza, retrocede o gira. La velocidad se aplica por PWM a las entradas del L9110. Imprime los valores de los canales por el monitor serie a 115200 baudios.

**Placa:** Arduino Mega u otra placa con `Serial1`

**Hardware:** Radiocontrol FlySky con receptor iBus, driver L9110, dos motores DC, placa con segundo puerto serie (por ejemplo Arduino Mega)

**Conexiones:** Salida iBus del receptor al RX de `Serial1`; motor A en los pines 3 y 5; motor B en los pines 6 y 11.

**Origen:** Versión modificada por mí a partir de un ejemplo público de la comunidad. Los cambios son la adaptación a mi hardware (pines, driver y rangos del radiocontrol) y la lógica de movimiento; la estructura general proviene del ejemplo original.

**Librerías:** IBusBM

**Código:** [`Carro_RC_L9110_iBus/`](Carro_RC_L9110_iBus/)

---

## Prueba_Receptor_iBus_L9110

**Qué hace:** Prueba (trabajo en curso) de lectura iBus propia para el carro con L9110.

**Para qué sirve:** Experimento previo a `Carro_RC_L9110_iBus`: leer el protocolo iBus a mano, sin librería. A pesar de su nombre original ("sbus"), el protocolo que decodifica es iBus.

**Cómo funciona:** Reconstruye en `readRx()` los paquetes de 32 bytes del receptor (cabecera `0x20 0x40`) y extrae seis canales de 16 bits que mapea a 0–255. El control de los motores conserva la lógica por `pulseIn` del carro de señal PWM, por lo que la integración **no está terminada**. Además usa el mismo puerto serie para el receptor y para imprimir datos.

**Placa:** Arduino Uno

**Hardware:** Radiocontrol FlySky con receptor iBus, driver L9110, dos motores DC

**Conexiones:** Motor A en los pines 3 y 5; motor B en los pines 6 y 11; salida iBus del receptor en el RX de la placa.

**Origen:** Versión modificada por mí a partir de un ejemplo público de la comunidad. Los cambios son la adaptación a mi hardware (pines, driver y rangos del radiocontrol) y la lógica de movimiento; la estructura general proviene del ejemplo original.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Prueba_Receptor_iBus_L9110/`](Prueba_Receptor_iBus_L9110/)

---

## Prueba_Carro_RC_L298N

**Qué hace:** Prueba de un carro con puente H L298N controlado con dos canales del radiocontrol.

**Para qué sirve:** Comprobar el sentido de giro de cada motor y los valores que entrega cada canal del receptor.

**Cómo funciona:** Mide con `pulseIn` dos canales (pines 9 y 10) y cada uno maneja un motor: por debajo de 1300 µs lo gira en un sentido, por encima de 1500 µs en el otro y entre ambos valores lo detiene. Imprime el valor leído de cada canal para calibrarlos. Las salidas son digitales (sin control de velocidad).

**Placa:** Arduino Uno

**Hardware:** Radiocontrol con receptor, puente H L298N, dos motores DC

**Conexiones:** Canal 1 en el pin 9; canal 2 en el pin 10; motor 1 en los pines 5 y 6; motor 2 en los pines 7 y 8.

**Origen:** Versión modificada por mí a partir de un ejemplo público de la comunidad. Los cambios son la adaptación a mi hardware (pines, driver y rangos del radiocontrol) y la lógica de movimiento; la estructura general proviene del ejemplo original.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Prueba_Carro_RC_L298N/`](Prueba_Carro_RC_L298N/)

---

[← Volver al índice general](../README.md)
