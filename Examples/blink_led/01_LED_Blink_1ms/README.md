# 01 — LED Blink

A basic LED blinking example for the **WeAct Studio CH582F** development board using PlatformIO and the WCH NoneOS SDK.

This example demonstrates GPIO configuration, system clock initialization and software delays.

## 1. Hardware Requirements

- WeAct Studio CH582F development board
- USB Type-C data cable
- Computer with a USB port

No external programmer is required.

## 2. Software Requirements

| Software | Download |
|---|---|
| Visual Studio Code | [Download](https://code.visualstudio.com/) |
| PlatformIO IDE | [Download](https://platformio.org/install/ide?install=vscode) |
| Git | [Download](https://git-scm.com/downloads) |
| WCH USB Driver | [Download](https://www.wch-ic.com/downloads/CH372DRV_ZIP.html) |

## 3. Project Structure

```text
01_LED_Blink/
├── src/
│   └── main.c
├── platformio.ini
├── .gitignore
└── README.md
```

## 4. Pin Configuration

| Parameter | Value |
|---|---|
| Microcontroller | CH582F |
| GPIO Port | GPIOA |
| LED Pin | PA8 |
| Output Mode | Push-Pull |
| System Clock | 60 MHz |
| Toggle Interval | 200 ms |

## 5. PlatformIO Setup

### Step 1 — Install PlatformIO

1. Open Visual Studio Code.
2. Open Extensions using `Ctrl + Shift + X`.
3. Search for **PlatformIO IDE**.
4. Install the extension.
5. Restart Visual Studio Code.

### Step 2 — Install the CH32V Platform

Open the PlatformIO Core CLI terminal and execute the following command.

```bash
pio pkg install -g -p https://github.com/Community-PIO-CH32V/platform-ch32v.git
```

This is a one-time installation.

### Step 3 — Open the Project

1. Download or clone this repository.
2. Open Visual Studio Code.
3. Select **File → Open Folder**.
4. Select the `01_LED_Blink` folder.
5. Wait for PlatformIO to finish initializing.

## 6. PlatformIO Configuration

The `platformio.ini` file contains the following configuration.

```ini
[env:genericCH582F]
platform = ch32v
board = genericCH582F
framework = noneos-sdk
upload_protocol = isp
```

| Parameter | Description |
|---|---|
| `platform` | Community CH32V development platform |
| `board` | CH582F microcontroller |
| `framework` | WCH NoneOS SDK |
| `upload_protocol` | Native USB ISP programming |

## 7. Build the Firmware

Click the **✓ Build** button in the PlatformIO toolbar.

Alternatively, open the PlatformIO terminal and run:

```bash
pio run
```

A successful build displays:

```text
[SUCCESS]
```

The compiled firmware is generated inside:

```text
.pio/build/genericCH582F/
```

## 8. Enter USB Bootloader Mode

The CH582F supports firmware programming through its native USB bootloader.

1. Disconnect the development board from your computer.
2. Press and hold the **BOOT** button.
3. Connect the USB Type-C cable while holding BOOT.
4. Release the BOOT button.

On Windows, open Device Manager to verify that the board is detected.

With the WCH USB driver, the device may appear as:

```text
USB Module
```

A COM port is not required for native USB ISP programming.

## 9. Flash the Firmware

Click the **→ Upload** button in the PlatformIO toolbar.

Alternatively, run:

```bash
pio run --target upload
```

Wait for the upload to complete successfully.

If the application does not start automatically, press the RESET button or reconnect the board without holding BOOT.

## 10. Expected Output

The onboard LED should blink continuously.

| LED State | Duration |
|---|---|
| ON | 200 ms |
| OFF | 200 ms |
| Complete Cycle | 400 ms |
| Blink Frequency | 2.5 Hz |

## 11. Understanding the Code

### System Clock Initialization

```c
SetSysClock(CLK_SOURCE_PLL_60MHz);
```

Configures the system clock to 60 MHz.

### GPIO Configuration

```c
#define BLINKY_GPIO_PIN GPIO_Pin_8

GPIOA_SetBits(BLINKY_GPIO_PIN);
GPIOA_ModeCfg(BLINKY_GPIO_PIN, GPIO_ModeOut_PP_20mA);
```

Configures PA8 as a push-pull output.

### LED Blinking

```c
while (1)
{
    DelayMs(200);
    GPIOA_InverseBits(BLINKY_GPIO_PIN);
}
```

Toggles the LED state every 200 milliseconds.

## 12. Changing the Blink Speed

Modify the delay inside `main.c`.

```c
DelayMs(500);
```

| Delay | Blink Frequency |
|---|---|
| 100 ms | 5 Hz |
| 200 ms | 2.5 Hz |
| 500 ms | 1 Hz |
| 1000 ms | 0.5 Hz |

Rebuild and upload the firmware after making changes.

## 13. Troubleshooting

| Problem | Solution |
|---|---|
| Board not detected | Check the USB data cable and repeat the bootloader procedure. |
| Unknown platform `ch32v` | Install the CH32V platform using Step 5. |
| USB device not found | Verify the USB driver and bootloader mode. |
| `CH375DLL64.dll` missing | Install the WCH USB driver package and follow the wchisp Windows setup instructions. |
| LED does not blink | Verify the LED pin and reset the board after flashing. |

## 14. Useful PlatformIO Commands

| Command | Description |
|---|---|
| `pio run` | Build firmware |
| `pio run -t upload` | Build and flash firmware |
| `pio run -t clean` | Clean build files |
| `pio pkg list` | List installed project dependencies |

## 15. References

- [WeAct Studio CH582F Hardware](https://github.com/WeActStudio/WeActStudio.WCH-BLE-Core)
- [Community CH32V PlatformIO Platform](https://github.com/Community-PIO-CH32V/platform-ch32v)
- [WCH ISP Programmer](https://github.com/ch32-rs/wchisp)
- [PlatformIO Documentation](https://docs.platformio.org/)

---

**Author:** [Mukesh Jat](https://github.com/jatmukesh)

**Repository:** [WeAct-CH582F](https://github.com/jatmukesh/WeAct-CH582F)