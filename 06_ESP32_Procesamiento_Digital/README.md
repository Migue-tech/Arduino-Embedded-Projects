# ESP32 y procesamiento digital de señales

Generación y filtrado de señales en tiempo real con el ESP32: temporizador por hardware, ADC, DAC y ecuaciones de diferencia.

## Contenido

- [ESP32_Generador_Seno](#esp32_generador_seno) — Genera una señal compuesta por varias senoidales con el DAC del ESP32
- [ESP32_Filtro_FIR](#esp32_filtro_fir) — Filtro FIR de 201 coeficientes en tiempo real
- [ESP32_Oscilador_Coseno](#esp32_oscilador_coseno) — Oscilador coseno mediante una ecuación de diferencias de tercer orden
- [ESP32_Sistema_Primer_Orden](#esp32_sistema_primer_orden) — Emula en tiempo real un sistema discreto de primer orden

## ESP32_Generador_Seno

**Qué hace:** Genera una señal compuesta por varias senoidales con el DAC del ESP32.

**Para qué sirve:** Crear una señal de prueba con varias frecuencias para probar filtros.

**Cómo funciona:** Un temporizador por hardware marca el periodo de muestreo (0,2 ms). En cada tick suma varias senoidales (540 Hz, 150 Hz, 210 Hz y otras), limita el resultado a 0–3,2 V y lo escribe en el DAC.

**Placa:** ESP32

**Hardware:** ESP32 y osciloscopio

**Conexiones:** Salida del DAC en el pin 25.

**Librerías:** Ninguna (núcleo ESP32)

**Código:** [`ESP32_Generador_Seno/`](ESP32_Generador_Seno/)

---

## ESP32_Filtro_FIR

**Qué hace:** Filtro FIR de 201 coeficientes en tiempo real.

**Para qué sirve:** Filtrar una señal analógica con el ESP32 y comparar la entrada con la salida.

**Cómo funciona:** Cada 0,2 ms (5 kHz) lee el ADC, guarda la muestra en un buffer circular y calcula la convolución con los 201 coeficientes del filtro. La salida se escribe en el DAC. Un LED indica si el cálculo no terminó antes de la siguiente muestra.

**Placa:** ESP32

**Hardware:** ESP32, generador de señales y osciloscopio

**Conexiones:** Entrada en el pin 35 (ADC1); salida del DAC en el pin 25.

**Librerías:** Ninguna (núcleo ESP32)

**Código:** [`ESP32_Filtro_FIR/`](ESP32_Filtro_FIR/)

---

## ESP32_Oscilador_Coseno

**Qué hace:** Oscilador coseno mediante una ecuación de diferencias de tercer orden.

**Para qué sirve:** Generar una señal periódica de forma recursiva, sin tablas ni funciones trigonométricas.

**Cómo funciona:** El temporizador dispara el cálculo cada 100 ms. La ecuación recursiva, con coeficientes que producen un coseno, usa las tres muestras anteriores de la salida y de la entrada.

**Placa:** ESP32

**Hardware:** ESP32

**Conexiones:** ADC en el pin 36; DAC en el pin 25.

**Librerías:** Ninguna (núcleo ESP32)

**Código:** [`ESP32_Oscilador_Coseno/`](ESP32_Oscilador_Coseno/)

---

## ESP32_Sistema_Primer_Orden

**Qué hace:** Emula en tiempo real un sistema discreto de primer orden.

**Para qué sirve:** Probar una ecuación de diferencias de primer orden con muestreo por temporizador.

**Cómo funciona:** Cada 100 ms calcula la nueva salida a partir de la entrada, la entrada anterior y la salida anterior con los coeficientes `b = 0,95` y `a = 0,90`.

**Placa:** ESP32

**Hardware:** ESP32

**Conexiones:** ADC en el pin 36; DAC en el pin 25.

**Librerías:** Ninguna (núcleo ESP32)

**Código:** [`ESP32_Sistema_Primer_Orden/`](ESP32_Sistema_Primer_Orden/)

---

[← Volver al índice general](../README.md)
