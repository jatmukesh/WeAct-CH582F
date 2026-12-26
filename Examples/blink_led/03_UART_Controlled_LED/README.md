# 03 · UART-controlled LED

## Wiring

Use a **3.3 V logic USB-to-UART adapter** and a serial terminal. With power disconnected, wire the following signals. Power the board through its own USB cable. Leave adapter VCC disconnected.

| Adapter | CH582F |
| --- | --- |
| TX | PA6 (UART2 RX) |
| RX | PA7 (UART2 TX) |
| GND | GND |

UART2 leaves PA8 free for the LED. The adapter provides the terminal COM port. The board USB connection handles programming.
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

Open the adapter port at **115200 baud, 8 data bits, no parity, 1 stop bit, no flow control**. Use CR, LF or CRLF line endings. Reset to see `READY`.

| Send | Reply | LED |
| --- | --- | --- |
| ON | ON | Lit |
| OFF | OFF | Dark |
| Other nonempty line | ERR | Unchanged |

Commands ignore letter case. Spaces count as input. Empty lines are ignored.

If there is no reply, check the selected adapter port, crossed TX/RX, shared ground and line ending. Garbled text usually indicates a baud mismatch.
