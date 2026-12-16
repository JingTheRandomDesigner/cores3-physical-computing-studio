#pragma once
#include <Arduino.h>
#include <M5Unified.h>

// All examples share a landscape coordinate system with +y down.
inline void beginStudio(const char* id) {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    if (M5.Display.width() < M5.Display.height()) M5.Display.setRotation(1);
    M5.Display.fillScreen(0x0044);
    M5.Display.setTextColor(0xFFFF, 0x0044);
    M5.Display.setTextSize(2);
    Serial.println(id);
}

// One event per new contact. Call after M5.update().
inline bool tapped() {
    return M5.Touch.getDetail().wasPressed();
}
