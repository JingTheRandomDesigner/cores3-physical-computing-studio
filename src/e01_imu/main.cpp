#include "Studio.h"
unsigned long lastMs = 0, sampleMs = 0;
float x, y, z;
bool seen = false;

void setup() {
    beginStudio("E01");
    M5.Display.setCursor(16, 22);
    M5.Display.print("E01 / ACCELERATION");
}

// Poll frequently but report at 5 Hz so readings remain legible.
void loop() {
    M5.update();
    unsigned long now = millis();
    if (M5.Imu.update() & m5::IMU_Class::sensor_mask_accel) {
        auto a = M5.Imu.getImuData().accel;
        x = a.x; y = a.y; z = a.z;
        sampleMs = now;
        seen = true;
    }
    if (now - lastMs >= 200) {
        lastMs = now;
        bool valid = seen && now - sampleMs < 500;
        M5.Display.setCursor(18, 72);
        M5.Display.printf("X  %+6.3f g\n\n   Y  %+6.3f g\n\n   Z  %+6.3f g", x,y,z);
        M5.Display.setCursor(18, 199);
        M5.Display.print(valid ? "LIVE       " : "NO IMU DATA");
        Serial.printf("E01,%lu,%.3f,%.3f,%.3f,%s\n",now,x,y,z,valid?"live":"stale");
    }
    delay(2);
}
