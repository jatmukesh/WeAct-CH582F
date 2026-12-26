# 02 · Button-controlled LED

## Wiring

Use an external normally open push button between **PA4 and GND**. The internal pull-up holds PA4 high when released. On four-leg switches, use contacts that connect only when pressed. Wire with power disconnected. BOOT is used only for programming.
## Setup and native USB upload

Use a WeAct Studio CH582F, a USB data cable and PlatformIO Core (or the PlatformIO IDE terminal in VS Code). Install the WCH USB driver on Windows if needed. The onboard user LED on PA8 is active low. It starts off.

1. Open this example folder containing platformio.ini. Install the community platform once with Git available on PATH.
   ```powershell
   pio pkg install -g -p https://github.com/Community-PIO-CH32V/platform-ch32v.git
   ```
2. Build locally with `pio run`. PlatformIO installs the NoneOS SDK and compiler on the first build.
3. Unplug USB. Hold BOOT, plug in USB, then release BOOT. Windows may show **USB Module**. Native ISP needs no serial port.
4. Run `pio run -t upload`. After upload, reset without holding BOOT if the application does not start.

If ISP cannot find the board, repeat step 3 with a known data cable and check the WCH driver. Close other ISP programs before retrying.

## Try it

Hold the button to light PA8. Release it to turn the LED off. The firmware accepts each change after 20 matching samples spaced about 1 ms apart. Short taps may be ignored.

If the LED stays on, disconnect the switch and check for a permanent connection to ground. If it never lights, check that the switch joins PA4 to the board ground when pressed.
