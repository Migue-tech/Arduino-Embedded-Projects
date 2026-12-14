# Iluminación LED (proyecto Reconexión)

Firmware de la tira LED WS2812 del proyecto Reconexión (CDIO III). La aplicación en Python que lo controla está en el repositorio ProyectoCDIOIII.

## Contenido

- [Tira_LED_CDIO3_v1](#tira_led_cdio3_v1) — Primera versión: color fijo de una tira WS2812 elegido por serie
- [Tira_LED_CDIO3_v2](#tira_led_cdio3_v2) — Segunda versión: prepara los efectos de barrido y de teatro
- [Tira_LED_CDIO3_v3](#tira_led_cdio3_v3) — Versión final: colores y patrones de movimiento para 242 LED

## Tira_LED_CDIO3_v1

**Qué hace:** Primera versión: color fijo de una tira WS2812 elegido por serie.

**Para qué sirve:** Cambiar el color de la iluminación de la sala de terapia desde la aplicación.

**Cómo funciona:** Define seis colores. Al recibir un carácter por el puerto serie llena toda la tira con el color asociado.

**Placa:** Arduino Uno

**Hardware:** Tira de 8 LED direccionables WS2812

**Conexiones:** Datos de la tira en el pin 6.

**Librerías:** Adafruit NeoPixel

**Código:** [`Tira_LED_CDIO3_v1/`](Tira_LED_CDIO3_v1/)

---

## Tira_LED_CDIO3_v2

**Qué hace:** Segunda versión: prepara los efectos de barrido y de teatro.

**Para qué sirve:** Paso intermedio hacia los patrones de movimiento.

**Cómo funciona:** Inicializa la tira con brillo 100 y deja definidas, comentadas, las funciones de barrido de color y de efecto teatro.

**Placa:** Arduino Uno

**Hardware:** Tira de 8 LED WS2812

**Conexiones:** Datos de la tira en el pin 6.

**Librerías:** Adafruit NeoPixel

**Código:** [`Tira_LED_CDIO3_v2/`](Tira_LED_CDIO3_v2/)

---

## Tira_LED_CDIO3_v3

**Qué hace:** Versión final: colores y patrones de movimiento para 242 LED.

**Para qué sirve:** Firmware usado por la aplicación de Reconexión para mostrar colores y patrones durante la terapia.

**Cómo funciona:** Cada carácter recibido por serie cambia el color o activa un patrón: barrido de color, persecución tipo teatro o efecto de latido. Un indicador por patrón permite detenerlos al recibir un nuevo color.

**Placa:** Arduino Uno

**Hardware:** Tira de 242 LED WS2812, fuente de 5 V adecuada para la tira

**Conexiones:** Datos de la tira en el pin 6.

**Librerías:** Adafruit NeoPixel

**Código:** [`Tira_LED_CDIO3_v3/`](Tira_LED_CDIO3_v3/)

---

[← Volver al índice general](../README.md)
