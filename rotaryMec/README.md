## Compatibilità

La libreria `rotaryMec` è progettata per funzionare con qualsiasi microcontrollore
supportato dall’ecosistema Arduino, purché disponga di almeno due pin digitali
per i segnali dell’encoder (CLK e DT) e, opzionalmente, un terzo pin per il pulsante (SW).

### Microcontrollori compatibili (lista non esaustiva)

- Schede basate su **AVR**
  - Arduino UNO
  - Arduino Nano
  - Arduino Mega
  - Arduino Pro Mini

- Schede basate su **ESP32**
  - ESP32 DevKit
  - ESP32-WROOM
  - ESP32-WROVER
  - ESP32-S3 / C3 / C6

- Schede basate su **ESP8266**
  - NodeMCU
  - Wemos D1 Mini

- Schede basate su **ARM / SAMD**
  - Arduino Zero
  - MKR series
  - Adafruit Feather M0/M4
  - Teensy 3.x / 4.x

- Schede basate su **RP2040**
  - Raspberry Pi Pico
  - Arduino Nano RP2040 Connect

### Requisiti minimi

- 2 pin digitali per l’encoder (CLK, DT)
- 1 pin digitale opzionale per il pulsante (SW)
- Supporto per `pinMode()`, `digitalRead()` e `millis()`
- IDE Arduino o ambiente compatibile

La libreria non utilizza timer hardware né periferiche speciali, quindi è
altamente portabile e funziona sulla maggior parte delle piattaforme.
