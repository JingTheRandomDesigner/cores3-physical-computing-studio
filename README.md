# CoreS3 Studio
### Physical computing with VS Code, PlatformIO and an AI collaborator

Start with **Tilt and Flow**. Turn the CoreS3 screen into a shallow tray of coloured water. Tilt it to move water, lay it flat to watch it settle, and touch it to send a ripple across the surface. Everything runs on the board. No online service, external sensor or API key is needed for the firmware.

**Start here** · [Step-by-step fluid lab](course/fluid.md) · [Start another project](course/reuse.md) · [Voice drawing plan](course/voice.md) · [Instructor checks](course/instructor.md)

## First upload

1. Use an M5Stack **CoreS3** and a USB-C data cable. An ESP32-S3 chip on another board may have a different display, sensor or wiring. Upload replaces the running application. Save any previous project and check that you may replace the board firmware.
2. Install [VS Code](https://code.visualstudio.com/) and the [PlatformIO IDE extension](https://marketplace.visualstudio.com/items?itemName=platformio.platformio-ide). Let it finish and restart VS Code if prompted. GitHub Copilot Chat is optional. If using it, sign in with the account permitted by your school.
3. Extract the ZIP. Use **File → Open Folder** to open the directory containing AGENTS.md and platformio.ini. Do not create a second project. Review the files before trusting the workspace. The first build needs internet access for packages.
4. Connect one board. Click the PlatformIO alien icon. Under **Project Tasks → e00_board → General**, run **Build**, then **Upload**, then **Monitor**. If task labels vary, use the terminal commands below.
5. Confirm that E00 appears. Tap twice. Compare the display with the serial log. Close Monitor with Ctrl+C before a new upload. Go to the [fluid lab](course/fluid.md).

## Alternative command-line path

Open the command palette with Ctrl+Shift+P on Windows or Cmd+Shift+P on macOS. Choose **PlatformIO: New Terminal**. Run one line at a time from this directory.

```sh
pio device list
pio run -e e00_board
pio run -e e00_board -t upload
pio device monitor -b 115200
```

Replace e00_board with the desired name each time. Plain Build or Upload can select the default E00. Choose the named environment explicitly.

| Environment | Program | What to look for |
|---|---|---|
| e00_board | [Display and touch](src/e00_board/main.cpp) | Time and counted taps |
| e01_imu | [Accelerometer](src/e01_imu/main.cpp) | X, Y, Z in g and live status |
| e02_wave | [Automatic motion](src/e02_wave/main.cpp) | A repeating six-second tilt cycle, no IMU required |
| e03_fluid | [Interactive fluid](src/e03_fluid/main.cpp) | Three calibration prompts followed by live water |
| project | [Your own program](src/project/main.cpp) | A minimal touch response to replace |
| e10_preview | [Drawing preview](src/e10_preview/main.cpp) | Screen-only drawing from serial letters |

One upload replaces the previous application on the device. All source folders remain on the computer. You can re-upload any experiment.

## Ask your AI partner

Open Chat in Agent mode. Start a fresh chat for this folder. Try this prompt.

> Read AGENTS.md and PROJECT.md. I am a beginner using a CoreS3. Guide me through Tilt and Flow. Ask what physical response I expect before each test. Let me choose one visual or behavioural change. Keep the examples intact. Wait for my observations before recording a pass.

If your assistant does not discover the instructions automatically, attach both files to the conversation. Never share passwords, keys, personal details or voice recordings.

## Project records

[Current brief](PROJECT.md) · [Design](docs/design.md) · [Hardware](docs/hardware.md) · [Experiments and acceptance](docs/tests.md) · [Decisions and next steps](docs/progress.md) · [Technical references](reference/README.md)

The shared teaching instructions live in [AGENTS.md](AGENTS.md). Students edit their project and records. The downloadable template contains no completed student results.
