# Tilt and Touch verification

## Desktop tests

Both [C++ tests](tests/README.md) passed with the original settings. The inputs were simulated.

- The calibration test rejects invalid poses and checks the direction of motion along both axes.
- The water model maintains finite, nonnegative depths, conserves volume within the test tolerance and returns towards level.
- A centre disturbance propagates to nearby cells. Taps in the outer two cells are ignored. Reset restores uniform depth and zero velocity.

## CoreS3 checks

The following checks require a real board. Use the [quick start](README.md) and record results from your own setup.

| Action | Expected observation | Status |
| --- | --- | --- |
| Open a fresh extraction in VS Code and upload the default environment | PlatformIO builds e03_fluid and the screen displays FACE UP | Pending |
| Calibrate and lower each edge in turn | The dot and water move towards the lower edge | Pending |
| Lay flat and tap the centre | One ripple spreads outward | Pending |
| Tap E03 / RESET while level | The water flattens without recalibration | Pending |
| Briefly press the physical reset button | The first calibration prompt returns | Pending |
