#include "Surface.h"
lab::Water water;
lab::Surface surface;
unsigned long lastMs=0;

void setup() {
    beginStudio("E02");
    surface.begin();
    water.reset();
}

// An automatic left/right tilt isolates the model from sensor problems.
void loop() {
    M5.update();
    unsigned long now=millis();
    if (now-lastMs < lab::frameMs) { delay(1); return; }
    lastMs=now;
    lab::Pair tilt={0.36f*sinf((now%6000)*0.00104719755f),0};
    for (int i=0;i<lab::stepsPerFrame;++i) water.step(tilt);
    surface.draw(water,tilt,"E02 / AUTO");
}
