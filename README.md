# Tilt and Touch · M5Stack CoreS3

Tilt the screen to move the water towards the lower edge. Lay it flat and tap the centre to send out a ripple. The gold dot shows which way the board senses a tilt. The water keeps moving briefly after the dot returns to centre.

**Download** — On GitHub, choose **Code → Download ZIP**. You can also use **Use this template** to keep your own copy on GitHub.

## First upload

Use an **M5Stack CoreS3**, a **USB-C data cable** and a computer with internet access for the first build. The accelerometer and touchscreen are built in. Once uploaded, the simulation runs offline.

1. Install [VS Code](https://code.visualstudio.com/) and the [PlatformIO IDE extension](https://marketplace.visualstudio.com/items?itemName=platformio.platformio-ide). Wait for installation to finish. Reload VS Code if prompted.
2. Extract the ZIP. In VS Code, choose **File → Open Folder** and select the folder where you can see **platformio.ini** alongside **src** and **include**. The board and libraries are already configured.
3. Connect one CoreS3. Uploading replaces the current application on the device. Save any earlier work you need before proceeding.
4. Click the **PlatformIO** icon in the left sidebar. Under **Project Tasks → e03_fluid → General**, select **Upload**. This builds and writes the program. Allow time for the first download of tools and libraries. No terminal commands are required.
5. Look for **1 / 3   FACE UP** on the device. If you see a tap counter or an automatic wave, select **e03_fluid** and run **Upload** again.

## Calibrate after each restart

Keep the screen text upright. Hold each position still for **one second**, then tap the screen once and lift your finger. If the device says **Check pose and retry**, adjust the angle and repeat that step.

![Three calibration positions. First lay the device flat. Next raise the left edge. Finally raise the top edge.](calibration.svg)

| Screen prompt | Action |
| --- | --- |
| 1 / 3 FACE UP | Lay the CoreS3 screen-up on a level table. Hold and tap. |
| 2 / 3 RIGHT EDGE LOW | Raise the **left** edge by about 30° so the right edge stays low. Hold and tap. |
| 3 / 3 BOTTOM EDGE LOW | Start flat again. Raise the **top** edge by about 30° so the bottom edge stays low. Hold and tap. |

Return the board to level. You should see blue water, a gold dot at the upper right and **E03 / RESET** at the upper left.

## Check the interaction

| Try this | Expected response |
| --- | --- |
| Slowly lower the right edge, then the left. Repeat with the bottom and top. | The dot points towards the lower edge. Brighter water collects there. |
| Lay the device flat. Wait for the dot to centre, then tap the middle of the water once. | A ripple spreads from the contact point. Taps in the outer 10 pixels do not create ripples. |
| Tap **E03 / RESET** while level. | The surface flattens. Calibration stays in memory. |

To repeat calibration, briefly press the physical **RST** button. The on-screen reset only resets the water.

## If something goes wrong

- **Project Tasks is missing.** Verify the extension finished installing and the open folder contains platformio.ini. Try **Terminal → Run Task…** and select the PlatformIO upload task for e03_fluid. The PlatformIO toolbar upload arrow also works with e03_fluid selected.
- **No port or failed connection.** Close any serial monitor. Try another data cable or USB port. If needed, hold the CoreS3 reset button until the green LED lights, release it, then retry Upload. Briefly press reset after upload if the board stays in download mode.
- **Wrong direction.** Briefly press RST and recalibrate. For the second pose, lift the left edge. For the third, lift the top edge. Use the screen text to identify the edges.
- **Calibration is stuck or the water stays still.** Choose one test below in Project Tasks and select Upload. Each test replaces the current program. Upload **e03_fluid** again to return to the simulation.

| Optional test | What to check |
| --- | --- |
| e00_board | Two distinct taps should increase the counter by two. |
| e01_imu | Look for LIVE. Slowly tip the device and check whether X or Y changes. |
| e02_wave | Leave the board flat. The water and dot should move side to side automatically. |

## First experiment

After one successful run, change only **retention** in [include/Settings.h](include/Settings.h) from **0.985f** to **0.95f**. Save, upload e03_fluid again and recalibrate. Repeat the same tilt and return to level. Does the water settle sooner? Restore 0.985f to return to the original response.

Use the [experiment worksheet](PROJECT.md) to compare the two settings and the [verification checklist](CHECKS.md) to test your device. For an optional AI-assisted session, see [AGENTS.md](AGENTS.md). For implementation notes and desktop tests, see [tests/README.md](tests/README.md).

[CoreS3 hardware and download mode](https://docs.m5stack.com/en/core/CoreS3) · [PlatformIO for VS Code](https://docs.platformio.org/en/latest/integration/ide/vscode.html) · [CoreS3 board definition](https://docs.platformio.org/en/latest/boards/espressif32/m5stack-cores3.html)
