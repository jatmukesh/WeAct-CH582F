# LightCraft

Drive one 8×8 WS2812B matrix from a WeAct CH582F at 60 MHz. The library uses SPI0 DMA on PA14. Each example starts at brightness 10 out of 255.

## First light

1. Follow [Wiring](docs/Wiring.md) with power disconnected. Connect PA14 through a 5 V logic buffer to DIN, share ground and power the panel separately.
2. Install PlatformIO Core or the VS Code PlatformIO extension, Git and the WCH USB driver for Windows. Open this LightCraft folder. In a PlatformIO terminal, install the community platform once.

   ```powershell
   pio pkg install -g -p https://github.com/Community-PIO-CH32V/platform-ch32v.git
   ```

3. Build the default solid red demo with `pio run`, or select an environment.

   ```powershell
   pio run -e 02_RGB_Test
   ```

4. Hold BOOT while connecting the board USB data cable, then release BOOT. Windows may show USB Module. Run the upload command for the same environment.

   ```powershell
   pio run -e 02_RGB_Test -t upload
   ```

5. Reset without BOOT if needed. The panel should cycle through red, green and blue. Native USB ISP needs no COM port.

## Select a demo

| PlatformIO environment | Expected result |
| --- | --- |
| `01_Solid_Color` | Steady red panel |
| `02_RGB_Test` | Red, green and blue in sequence |
| `03_Rainbow` | Moving diagonal spectrum |
| `04_Breathing` | Aqua fade in and out |
| `05_LED_Chase` | Amber trail along alternating rows |
| `06_Matrix_Patterns` | Checkerboard alternating with an X |
| `07_Scrolling_Text` | LIGHTCRAFT 582! scrolling left |
| `08_Custom_Animation` | Bouncing comet with a fading trail |

Each environment compiles the six library sources with exactly one example main. To build all eight in PowerShell, run the following from the library root.

```powershell
foreach ($demo in Get-ChildItem examples -Directory) {
    pio run -e $demo.Name
    if ($LASTEXITCODE -ne 0) { break }
}
```

## Use in another project

Copy `include/`, `src/` and `library.json` into `lib/LightCraft/` in your PlatformIO project. Keep the LICENSE notice. Use this project configuration.

```ini
[env:weact]
platform = ch32v
board = genericCH582F
framework = noneos-sdk
board_build.f_cpu = 60000000L
build_flags = -DFREQ_SYS=60000000
upload_protocol = isp
```

In `src/main.c`, set the hardware clock before initializing the panel.

```c
#include <CH58x_common.h>
#include <lightcraft.h>

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    LightCraft_Init();
    LightCraft_SetBrightness(10);
    LightCraft_SetPixelXY(3, 4, 255, 0, 0);
    LightCraft_Show();
    for (;;) { }
}
```

See the [API reference](docs/API_Reference.md), [matrix mapping](docs/Matrix_Mapping.md) and [animation guide](docs/Animations.md).
