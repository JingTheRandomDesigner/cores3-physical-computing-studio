#include "Studio.h"
unsigned long tickMs = 0;
unsigned taps = 0;

void setup() {
    beginStudio("E00");
    M5.Display.setCursor(18, 24);
    M5.Display.printf("E00 / BOARD\n\n  %d x %d\n\n  Tap the screen.", M5.Display.width(), M5.Display.height());
}

// A moving clock proves that loop() is still running after startup.
void loop() {
    M5.update();
    bool hit = tapped();
    if (hit) ++taps;
    unsigned long now = millis();
    if (hit || now - tickMs >= 1000) {
        tickMs = now;
        M5.Display.setCursor(18, 145);
        M5.Display.printf("Time  %lu s\n\n  Taps  %u", now / 1000, taps);
        Serial.printf("E00 ms=%lu taps=%u\n", now, taps);
    }
    delay(2);
}
