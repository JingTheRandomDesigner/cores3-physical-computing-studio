# Tilt and Touch

**Design question** — How long should the water continue to move after the user stops tilting the screen?

Start with the [first upload and calibration guide](README.md). Run **e03_fluid** on a CoreS3. The [application](src/e03_fluid/main.cpp) combines the accelerometer and touch input with a shallow-water model.

## Compare two settings

1. Begin with the original [settings](include/Settings.h). Hold the right edge low for two seconds and then return to level. Time the motion from the moment the gold dot centres until the surface appears still for one second.
2. Repeat three times. Keep the tilt angle and hold time consistent. Reset the water between trials.
3. Change only the retention value to 0.95f. Upload, recalibrate and repeat the three trials. Restore 0.985f to recover the starting behaviour.

| Retention | Trial 1 (s) | Trial 2 (s) | Trial 3 (s) | Observations |
| --- | --- | --- | --- | --- |
| 0.985f | | | | |
| 0.95f | | | | |

Which version feels closer to the material you intended to simulate? Describe one observation that informed your choice.
