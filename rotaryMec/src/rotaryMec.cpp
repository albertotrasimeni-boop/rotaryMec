#include "rotaryMec.h"

rotaryMec::rotaryMec(uint8_t clkPin,
                     uint8_t dtPin,
                     uint8_t swPin,
                     bool useSwitch,
                     uint16_t debounceEnc,
                     bool reverse,
                     uint16_t rotationStableTime,
                     uint16_t buttonStableTime)
{
    _clkPin = clkPin;
    _dtPin = dtPin;
    _swPin = swPin;
    _useSwitch = useSwitch;

    _debounceEnc = debounceEnc;
    _rotationStableTime = rotationStableTime;
    _buttonStableTime = buttonStableTime;

    _reverse = reverse;

    _rotation = 0;
    _lastEncChange = 0;
    _lastClkState = HIGH;

    _buttonPressed = false;
    _buttonPressStart = 0;
}

void rotaryMec::begin() {
    pinMode(_clkPin, INPUT_PULLUP);
    pinMode(_dtPin, INPUT_PULLUP);
    if (_useSwitch) pinMode(_swPin, INPUT_PULLUP);

    _lastClkState = digitalRead(_clkPin);
}

void rotaryMec::update() {
    uint32_t now = millis();

    // --- ROTAZIONE ---
    uint8_t clkState = digitalRead(_clkPin);

    if (clkState != _lastClkState) {
        if (now - _lastEncChange >= _debounceEnc) {

            // Controllo stabilità rotazione
            if (now - _lastEncChange >= _rotationStableTime) {

                int8_t step;

                if (digitalRead(_dtPin) != clkState) {
                    step = +1;
                } else {
                    step = -1;
                }

                // Applica reverse
                if (_reverse) step = -step;

                _rotation += step;
            }

            _lastEncChange = now;
        }

        _lastClkState = clkState;
    }

    // --- PULSANTE ---
    if (_useSwitch) {
        uint8_t swState = digitalRead(_swPin);

        if (swState == LOW && !_buttonPressed) {
            _buttonPressed = true;
            _buttonPressStart = now;
        }

        if (swState == HIGH && _buttonPressed) {
            _buttonPressed = false;
        }
    }
}

int8_t rotaryMec::getRotation() {
    int8_t r = _rotation;
    _rotation = 0;
    return r;
}

bool rotaryMec::isButtonPressed() {
    if (!_useSwitch) return false;
    return _buttonPressed;
}

bool rotaryMec::isButtonLongPress() {
    if (!_useSwitch) return false;
    if (_buttonPressed && (millis() - _buttonPressStart >= _buttonStableTime)) {
        return true;
    }
    return false;
}
