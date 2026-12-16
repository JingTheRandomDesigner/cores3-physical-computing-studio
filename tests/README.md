# Optional desktop checks

The device program starts in [main.cpp](../src/e03_fluid/main.cpp). [Tilt.h](../include/Tilt.h) learns the screen axes from the calibration poses. [Water.h](../include/Water.h) models fluid depth and velocity on a 64 × 48 grid. [Surface.h](../include/Surface.h) maps depth and slope to colour. The simulation uses three fixed steps per frame, so its apparent speed varies with rendering performance.

From the project root with a C++11 compiler, run the following commands in a shell such as Bash.

```sh
g++ -std=c++11 -O2 -Iinclude tests/physics.cpp -o /tmp/cores3-physics
/tmp/cores3-physics
g++ -std=c++11 -O2 -Iinclude tests/touch.cpp -o /tmp/cores3-touch
/tmp/cores3-touch
```

Run these with the original settings and assertions enabled. The first test checks synthetic accelerometer poses, flow direction, volume, stability and settling. The second calls the water model directly to check a centre ripple, ignored edges and reset.

## Before distributing to a class

The C++ source in src/ and include/ matches the original CoreS3 Studio archive. Its verification record reports an Arduino CLI build of E03. A fresh PlatformIO build and physical checks of this package remain pending.

1. Extract the ZIP on a machine with a fresh PlatformIO installation. Confirm that the default upload gives the FACE UP prompt.
2. Perform the three poses, then check all four directions, a tap at the centre, and the on-screen reset as described in the [quick start](../README.md).
3. Power cycle the device, repeat calibration and check whether the same tilts produce the same directions. Record the board model, build result and observed behaviour.
