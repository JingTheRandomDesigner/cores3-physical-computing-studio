# Verification record

The target is M5Stack CoreS3 using the Arduino framework. The source archive contains no binaries, credentials, machine-specific ports or prefilled student observations.

## Physical verification pending

No board was attached during preparation. Upload, serial enumeration, actual sensor orientation, screen refresh, touch handling, perceived settling time and usability must be checked on a CoreS3. See [instructor checks](course/instructor.md). The voice extension implements a serial-to-screen test only.

## Desktop checks

- The host regression test passed with the shipped settings. It exercises calibration and rejection of invalid poses, signed horizontal and vertical response, nonnegative finite depths, total volume and return to level.
- The trace in reference/synthetic-response.csv is generated with tests/response.cpp. It uses synthetic forces and the default settings.
- The copy helper was tested on a fresh tree and on a repeated call. A repeated call stopped without replacing project work.

## Firmware compilation

All six main.cpp programs compiled and linked for the CoreS3 with the ESP32-S3 Xtensa toolchain, Arduino-ESP32 2.0.17, M5Unified 0.2.24 and M5GFX 0.2.31. This check used the Arduino CLI CoreS3 build recipe and shared compiled libraries. A separate full Arduino CLI E03 build produced a firmware image using 466,413 bytes of program storage and 71,672 bytes of global data. These figures exclude runtime allocations such as the screen buffer.

PlatformIO was also checked on E00 with local copies of dependencies. Some registry mirror requests failed, so a clean six-environment download and build in VS Code remains to be verified on a classroom machine. No prebuilt dependencies are required in the student folder.
