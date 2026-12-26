# 04 · Web Bluetooth LED

Control the onboard PA8 LED directly from a Bluetooth Low Energy browser. No external wiring or serial adapter is needed. Use a BLE-capable computer with Bluetooth enabled, Chrome or Edge with Web Bluetooth support and Python 3 for the local page.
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

1. From this example directory, serve only the Web folder on loopback.
   ```powershell
   py -3 -m http.server 8000 --bind 127.0.0.1 --directory Web
   ```
   On systems with python3, replace `py -3` with `python3`.
2. Open [the local controller](http://127.0.0.1:8000/) on the same computer. Use HTTPS if hosting remotely. Plain HTTP over a LAN is unsuitable for Web Bluetooth.
3. Click **Connect Bluetooth** and choose **CH582F LED**. Click **On** or **Off** and check PA8. The page displays the last acknowledged write. It cannot measure the LED.
4. Disconnect to allow another client. The LED retains its setting until the next command or reset. Stop the server with Ctrl+C.

## GATT protocol

| Item | Value |
| --- | --- |
| Advertised service | `77320001-9c12-48db-8c60-0d64b1d31001` |
| Control characteristic | `77320002-9c12-48db-8c60-0d64b1d31001` |
| Write with response | One binary byte, `0x01` on or `0x00` off |

No pairing or authentication is required. Nearby clients can control this demo. The WCH BLE stack archive, matching headers and HAL in src/vendor are included for WCH microcontrollers. Keep the vendor notices. PlatformIO supplies the remaining NoneOS drivers and startup code.

## Troubleshooting

- Disabled connection button — check browser support and the loopback URL.
- Board missing — reset outside BOOT mode, enable Bluetooth and disconnect other clients. Check OS permissions for browser Bluetooth access.
- Rapid continuous blinking — GATT registration failed. Rebuild with the bundled stack and matching headers.
- Write failed — reconnect. After switching firmware, remove stale Bluetooth device entries if the OS cached different services.
