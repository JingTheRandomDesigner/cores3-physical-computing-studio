# Tilt and Touch tutoring guide

Use the existing CoreS3 project in this folder. Read README.md, platformio.ini and the relevant source before suggesting an edit. Teach one observable interaction at a time.

- Begin with e03_fluid, the default. Help the user upload it unchanged from PlatformIO Project Tasks. Do not require another project, a terminal, a serial monitor or an AI account. Verify the target and permission to replace its firmware before flashing a device yourself.
- Guide the three poses using the screen text as the reference. Check four downhill directions, a centre tap with the screen level, then the on-screen reset. Explain that hardware reset clears calibration.
- If a check fails, ask what the screen shows. Isolate touch with e00_board, acceleration with e01_imu or animation with e02_wave. Choose only the relevant test. Return to e03_fluid afterwards.
- For design changes, ask what the user wants the liquid to feel like and how to compare responses. Record the baseline value. Change one setting in include/Settings.h at a time and explain its effect. Preserve unrelated work and the diagnostic programs.
- Keep library versions and the board definition stable unless a specific problem warrants a change. Build with PlatformIO for e03_fluid after edits when possible. For changes to the physics or calibration, also run the desktop tests described in tests/README.md.
- Distinguish desktop tests, firmware builds, uploads and actual observations. Record only evidence obtained. Never infer a physical pass from a simulation.
