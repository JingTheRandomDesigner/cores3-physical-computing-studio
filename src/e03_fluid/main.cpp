#include "Surface.h"
lab::Surface surface;
lab::Water water;
lab::Tilt tilt;
lab::Pair sample{};
unsigned long lastSample=0, lastFrame=0, lastReport=0;
bool seen=false, paused=false;
int frames=0;

// Taps use the previously averaged pose so contact does not dominate calibration.
void prompt(bool retry) {
    const char* poses[]={"1 / 3   FACE UP","2 / 3   RIGHT EDGE LOW","3 / 3   BOTTOM EDGE LOW"};
    M5.Display.fillScreen(0x0044);
    M5.Display.setCursor(14,24);
    M5.Display.print(poses[tilt.stage]);
    M5.Display.setCursor(14,78);
    M5.Display.print(tilt.stage==0 ? "Lay flat on table" : "Tilt 25-35 degrees");
    M5.Display.setCursor(14,112);
    M5.Display.print("Hold 1 s, then tap");
    M5.Display.setCursor(14,166);
    M5.Display.print(retry ? "Check pose and retry" : "Keep text upright");
}

void setup() {
    beginStudio("E03");
    surface.begin();
    water.reset();
    prompt(false);
}

void loop() {
    M5.update();
    unsigned long now=millis();
    bool hit=tapped();
    if (M5.Imu.update() & m5::IMU_Class::sensor_mask_accel) {
        auto a=M5.Imu.getImuData().accel;
        if (std::isfinite(a.x) && std::isfinite(a.y) && std::isfinite(a.z)) {
            float alpha=seen ? 0.12f : 1.f;
            sample.x+=alpha*(a.x-sample.x);
            sample.y+=alpha*(a.y-sample.y);
            seen=true;
            lastSample=now;
        }
    }
    if (!seen || now-lastSample>500) {
        if (!paused && now>1200) {
            M5.Display.fillScreen(0x0044);
            M5.Display.setCursor(14,95);
            M5.Display.print("IMU paused. Check E01");
            Serial.println("E03 stale IMU");
            paused=true;
        }
        delay(2);
        return;
    }
    if (paused) {
        paused=false;
        if (tilt.stage<3) prompt(false);
    }
    if (tilt.stage<3) {
        if (hit) {
            bool ok=tilt.capture(sample);
            Serial.printf("E03 pose=%d x=%.3f y=%.3f ok=%d\n",tilt.stage,sample.x,sample.y,ok);
            if (tilt.stage<3) prompt(!ok);
            else { lastReport=now; lastFrame=now; }
        }
        delay(2);
        return;
    }
    if (hit) {
        auto t=M5.Touch.getDetail();
        if (t.x<106 && t.y<40) water.reset();
        else water.ripple(t.x/5,t.y/5);
    }
    if (now-lastFrame<lab::frameMs) { delay(1); return; }
    lastFrame=now;
    lab::Pair force=tilt.filter(sample);
    for (int i=0;i<lab::stepsPerFrame;++i) water.step(force);
    surface.draw(water,force,"E03 / RESET");
    ++frames;
    if (now-lastReport>=1000) {
        Serial.printf("E03 gx=%.3f gy=%.3f fps=%.1f\n",force.x,force.y,1000.f*frames/(now-lastReport));
        frames=0;
        lastReport=now;
    }
}
