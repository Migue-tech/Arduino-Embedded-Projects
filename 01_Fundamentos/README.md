# Fundamentos de electrónica digital y analógica

Ejercicios básicos de entradas y salidas: LED, pulsadores, potenciómetros, comunicación serie, interrupciones, pantallas y multiplexación. Sirven como punto de partida para entender cada periférico antes de usarlo en proyectos más grandes.

## Contenido

- [Brillo_LED_con_Potenciometro](#brillo_led_con_potenciometro) — Regula el brillo de un LED con un potenciómetro
- [Brillo_LED_RGB_con_Potenciometros](#brillo_led_rgb_con_potenciometros) — Mezcla de color de un LED RGB con tres potenciómetros
- [Brillo_LED_Escalonado](#brillo_led_escalonado) — Sube el brillo de un LED en pasos que se duplican
- [Pulsador_y_LED](#pulsador_y_led) — Enciende un LED según el estado de un pulsador
- [Pulsador_y_LED_en_LCD](#pulsador_y_led_en_lcd) — Muestra en un LCD si el LED está encendido o apagado
- [Potenciometro_Puerto_Serial](#potenciometro_puerto_serial) — Envía la lectura de un potenciómetro por el puerto serie
- [LED_desde_PC](#led_desde_pc) — Enciende y apaga un LED con comandos desde el computador
- [Final_de_Carrera_con_Interrupcion](#final_de_carrera_con_interrupcion) — Atiende un final de carrera con una interrupción externa
- [Display_7_Segmentos](#display_7_segmentos) — Muestra dígitos en un display de siete segmentos de cuatro posiciones
- [LCD_Porcentaje_LED](#lcd_porcentaje_led) — Controla el brillo de un LED y muestra el porcentaje y el voltaje en un LCD
- [Matriz_LED_8x8](#matriz_led_8x8) — Dibuja caras en una matriz de LED de 8×8 con manipulación directa de puertos

## Brillo_LED_con_Potenciometro

**Qué hace:** Regula el brillo de un LED con un potenciómetro.

**Para qué sirve:** Introducción a la lectura analógica y a la salida PWM.

**Cómo funciona:** Lee el potenciómetro con `analogRead` (0–1023), lo convierte a 0–255 con `map` y lo aplica al LED con `analogWrite`. Se actualiza cada 100 ms.

**Placa:** Arduino Uno

**Hardware:** LED, resistencia, potenciómetro

**Conexiones:** Potenciómetro en A0; LED en el pin 6 (PWM).

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Brillo_LED_con_Potenciometro/`](Brillo_LED_con_Potenciometro/)

---

## Brillo_LED_RGB_con_Potenciometros

**Qué hace:** Mezcla de color de un LED RGB con tres potenciómetros.

**Para qué sirve:** Mostrar cómo se combinan los canales rojo, verde y azul.

**Cómo funciona:** Cada potenciómetro se lee con `analogRead`, se divide entre 4 para pasar de 10 a 8 bits y se envía por PWM al canal de color correspondiente.

**Placa:** Arduino Uno

**Hardware:** LED RGB, tres resistencias, tres potenciómetros

**Conexiones:** Potenciómetros en A0 (rojo), A1 (verde) y A2 (azul); LED en los pines 3, 5 y 6 (PWM).

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Brillo_LED_RGB_con_Potenciometros/`](Brillo_LED_RGB_con_Potenciometros/)

---

## Brillo_LED_Escalonado

**Qué hace:** Sube el brillo de un LED en pasos que se duplican.

**Para qué sirve:** Prueba rápida de `analogWrite` con valores crecientes.

**Cómo funciona:** Parte de un brillo de 10 y lo duplica cada segundo. Como `analogWrite` solo admite 0–255, el valor se desborda al superar 255 y el ciclo vuelve a empezar.

**Placa:** Arduino Uno

**Hardware:** LED, resistencia

**Conexiones:** LED en el pin 6 (PWM).

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Brillo_LED_Escalonado/`](Brillo_LED_Escalonado/)

---

## Pulsador_y_LED

**Qué hace:** Enciende un LED según el estado de un pulsador.

**Para qué sirve:** Introducción a la lectura de entradas digitales.

**Cómo funciona:** Lee el pulsador con `digitalRead`. El LED del pin 9 permanece encendido mientras el pulsador no está presionado y se apaga al presionarlo.

**Placa:** Arduino Uno

**Hardware:** Pulsador con resistencia de 10 kΩ, LED con resistencia de 330 Ω

**Conexiones:** Pulsador en el pin 2; LED en el pin 9.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Pulsador_y_LED/`](Pulsador_y_LED/)

---

## Pulsador_y_LED_en_LCD

**Qué hace:** Muestra en un LCD si el LED está encendido o apagado.

**Para qué sirve:** Combinar una entrada digital con una pantalla I²C.

**Cómo funciona:** Lee el pulsador: con la entrada en HIGH enciende el LED del pin 13 y escribe "Led Encendido" en el LCD; con la entrada en LOW lo apaga y escribe "Led Apagado".

**Placa:** Arduino Uno

**Hardware:** Pulsador, LED, LCD 16×2 con adaptador I²C (dirección 0x27)

**Conexiones:** Pulsador en el pin 2; LED en el pin 13; LCD en SDA/SCL.

**Librerías:** LiquidCrystal_I2C

**Código:** [`Pulsador_y_LED_en_LCD/`](Pulsador_y_LED_en_LCD/)

---

## Potenciometro_Puerto_Serial

**Qué hace:** Envía la lectura de un potenciómetro por el puerto serie.

**Para qué sirve:** Visualizar una señal analógica en el Monitor Serie o en el Serial Plotter.

**Cómo funciona:** Lee A0 cada 50 ms y la imprime a 9600 baudios.

**Placa:** Arduino Uno

**Hardware:** Potenciómetro

**Conexiones:** Potenciómetro en A0.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Potenciometro_Puerto_Serial/`](Potenciometro_Puerto_Serial/)

---

## LED_desde_PC

**Qué hace:** Enciende y apaga un LED con comandos desde el computador.

**Para qué sirve:** Base de la comunicación serie bidireccional entre el computador y el Arduino.

**Cómo funciona:** Espera un carácter por el puerto serie: `e` enciende el LED del pin 13 y `a` lo apaga.

**Placa:** Arduino Uno

**Hardware:** LED integrado o externo

**Conexiones:** LED en el pin 13; serie a 9600 baudios.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`LED_desde_PC/`](LED_desde_PC/)

---

## Final_de_Carrera_con_Interrupcion

**Qué hace:** Atiende un final de carrera con una interrupción externa.

**Para qué sirve:** Detectar el accionamiento de un interruptor sin consultar el pin constantemente.

**Cómo funciona:** El pin 2 usa la resistencia interna *pull-up* y dispara una interrupción en el flanco de bajada. La rutina de servicio invierte el LED del pin 13 e imprime un mensaje por serie.

**Placa:** Arduino Uno

**Hardware:** Final de carrera o pulsador, LED

**Conexiones:** Final de carrera en el pin 2 (INT0); LED en el pin 13.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Final_de_Carrera_con_Interrupcion/`](Final_de_Carrera_con_Interrupcion/)

---

## Display_7_Segmentos

**Qué hace:** Muestra dígitos en un display de siete segmentos de cuatro posiciones.

**Para qué sirve:** Practicar el control de segmentos y la selección de dígitos.

**Cómo funciona:** Activa a mano cada segmento (a–g) y la línea de selección de cada dígito, mostrando una secuencia de números con pausas de 1 a 2 segundos.

**Placa:** Arduino Uno

**Hardware:** Display de 7 segmentos de 4 dígitos, resistencias

**Conexiones:** Segmentos a–g en los pines 2, 3, 4, 5, 6, 7 y 8; selección de dígito en los pines 9 a 12.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Display_7_Segmentos/`](Display_7_Segmentos/)

---

## LCD_Porcentaje_LED

**Qué hace:** Controla el brillo de un LED y muestra el porcentaje y el voltaje en un LCD.

**Para qué sirve:** Mostrar al usuario el valor de una magnitud calculada a partir de una lectura analógica.

**Cómo funciona:** Convierte la lectura del potenciómetro a PWM, calcula el porcentaje de brillo y el voltaje equivalente (0–5 V) y alterna ambos en el LCD cada pocos segundos.

**Placa:** Arduino Uno

**Hardware:** LED, potenciómetro, LCD 16×2 I²C (0x27)

**Conexiones:** Potenciómetro en A0; LED en el pin 6 (PWM); LCD en SDA/SCL.

**Librerías:** LiquidCrystal_I2C

**Código:** [`LCD_Porcentaje_LED/`](LCD_Porcentaje_LED/)

---

## Matriz_LED_8x8

**Qué hace:** Dibuja caras en una matriz de LED de 8×8 con manipulación directa de puertos.

**Para qué sirve:** Reto de Sistemas Digitales II: multiplexar una matriz de 64 LED usando los registros del microcontrolador.

**Cómo funciona:** Configura `DDRB`, `DDRC` y `DDRD` como salidas y recorre las ocho filas con `PORTB`, `PORTC` y `PORTD`. Cada fila toma su patrón de un arreglo de bytes con cuatro expresiones (feliz, neutra, dormida y mojada).

**Placa:** Arduino Uno

**Hardware:** Matriz de LED 8×8 con resistencias

**Conexiones:** Filas en los pines 4 a 11; columnas en los pines 12, 13 y A0 a A5.

**Librerías:** Ninguna (solo núcleo de Arduino)

**Código:** [`Matriz_LED_8x8/`](Matriz_LED_8x8/)

---

[← Volver al índice general](../README.md)
