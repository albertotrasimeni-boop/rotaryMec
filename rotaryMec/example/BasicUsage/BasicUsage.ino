// ============================================================================
//  Esempio di utilizzo della libreria rotaryMec con pulsante (SW) attivo
// ============================================================================
//
//  Collegamenti hardware (validi per qualsiasi microcontrollore):
//  --------------------------------------------------------------
//  • CLK → pin digitale (es. 33)
//  • DT  → pin digitale (es. 25)
//  • SW  → pin digitale (es. 26)  // pulsante integrato dell’encoder
//
//  Configurazione libreria:
//  ------------------------
//  • useSW = true
//  • debounce encoder = 180 ms
//  • reverse = true
//  • rotationStableTime = 180 ms
//  • buttonStableTime = 550 ms
//
// ============================================================================

#include <rotaryMec.h>

#define ENC_CLK 33
#define ENC_DT  25
#define ENC_SW  26

// Costruttore completo:
// rotaryMec(clkPin, dtPin, swPin, useSW, debounceEnc, reverse, rotationStableTime, buttonStableTime)
rotaryMec enc(ENC_CLK, ENC_DT, ENC_SW, true, 180, true, 180, 550);

void setup() {
    Serial.begin(115200);
    enc.begin();
}

void loop() {
    enc.update();

    // --- Lettura rotazione encoder ---
    int delta = enc.getRotation();
    if (delta != 0) {
        Serial.print("Rotazione: ");
        Serial.println(delta);
    }

    // --- Lettura pulsante encoder ---
    if (enc.wasClicked()) {
        Serial.println("Pulsante cliccato");
    }
}
