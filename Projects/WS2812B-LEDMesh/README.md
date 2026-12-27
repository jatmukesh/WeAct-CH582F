# WS2812B-LEDMesh · LightCraft Studio

Control a single 8×8 WS2812B panel from a WeAct CH582F over a direct Bluetooth Low Energy connection. The board renders all twelve modes locally. The browser can also simulate the panel offline. This project uses a single BLE peripheral without mesh routing.

![LightCraft Studio desktop preview](images/desktop.png)

[Mobile screenshot](images/mobile.png) · [Wiring](docs/Wiring.md) · [Studio guide](docs/Web_Controller.md) · [BLE protocol](docs/BLE_Protocol.md) · [Troubleshooting](docs/Troubleshooting.md)

## Preview in a browser

Open Web/index.html for offline editing. For Bluetooth, use a compatible browser on a BLE-capable computer. From this project directory, serve the Web directory on loopback with Python 3.

```powershell
py -3 -m http.server 8000 --bind 127.0.0.1 --directory Web
```

Open [LightCraft Studio](http://127.0.0.1:8000/) on the same computer. Use HTTPS for a remote phone. No backend, build step or internet connection is needed for the web app. Stop the local server with Ctrl+C.

## Build and upload

1. Wire the unpowered panel following the [diagram](images/wiring.svg). Use PA14, a 5 V logic buffer, separate panel power and a shared ground. Pixel 1 is at the top left. Every row runs left to right, matching Studio.
2. Install PlatformIO Core or the VS Code PlatformIO extension, Git and the WCH USB driver on Windows. Open this project directory. Install the community platform once, then build.

   ```powershell
   pio pkg install -g -p https://github.com/Community-PIO-CH32V/platform-ch32v.git
   pio run -e genericCH582F
   ```

3. For native USB ISP, hold BOOT while plugging in the USB data cable. Release BOOT. Windows may list USB Module. No serial port is required.

   ```powershell
   pio run -e genericCH582F -t upload
   ```

4. Reset without BOOT if needed. The initial panel is solid lime. In Studio, choose **Connect → LightCraft**. Connecting replaces the panel state with the current preview. Check the RGB order with a solid red design before running an effect.

## Project layout

- src and include contain the application, BLE service, packet parser and TMOS animation task. The WCH stack and HAL are in src/vendor. The WCH config header is renamed to avoid clashing with the app config.
- lib/LightCraft contains the local 0.1.0 sources, headers and manifest. Its upstream README describes the full library distribution. Build this application from the project root.
- Web contains static HTML, CSS, JavaScript and SVG assets. Images in images/ are real browser renders and a wiring diagram.

The firmware runs at 60 MHz. A project-only linker wrapper starts SPI0 DMA without waiting for completion. The next frame checks the completion flag before reusing the buffer. Brightness maps 0–100% to 0–30 out of 255. This software cap is independent of supply sizing.

The BLE demo accepts nearby clients without authentication. Do not use it for sensitive control. No cloud storage is involved.
