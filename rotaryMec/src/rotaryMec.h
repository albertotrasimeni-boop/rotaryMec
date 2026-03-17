#ifndef ROTARY_MEC_H
#define ROTARY_MEC_H

#include <Arduino.h>

class rotaryMec {
public:
    rotaryMec(uint8_t clkPin,
              uint8_t dtPin,
              uint8_t swPin,
              bool useSwitch,
              uint16_t debounceEnc,
              bool reverse,
              uint16_t rotationStableTime,
              uint16_t buttonStableTime);

    void begin();
    void update();

    int8_t getRotation();
    bool isButtonPressed();
    bool isButtonLongPress();

private:
    // Pin
    uint8_t _clkPin;
    uint8_t _dtPin;
    uint8_t _swPin;
    bool _useSwitch;

    // Tempi configurabili
    uint16_t _debounceEnc;          // anti-rimbalzo encoder
    uint16_t _rotationStableTime;   // stabilità rotazione
    uint16_t _buttonStableTime;     // stabilità pulsante

    bool _reverse;

    // Stato encoder
    int8_t _rotation;
    uint32_t _lastEncChange;
    uint8_t _lastClkState;

    // Stato pulsante
    bool _buttonPressed;
    uint32_t _buttonPressStart;
};

#endif
