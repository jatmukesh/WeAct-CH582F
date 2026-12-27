# LightCraft API

Include `<lightcraft.h>`. The API uses one shared 8×8 canvas. Call it from one execution context. RGB channels and brightness use values from 0 through 255.

## Canvas and output

| Call | Behavior |
| --- | --- |
| `LightCraft_Init()` | After setting the clock to 60 MHz, configure SPI0, set brightness 10, reset rotation to 0° and select straight rows and send black. |
| `LightCraft_SetBrightness(level)` | Scale output on the next Show. Zero blanks the display and 255 preserves the original channel values. |
| `LightCraft_SetPixelXY(x,y,r,g,b)` | Write one logical pixel. Out-of-range coordinates are ignored. |
| `LightCraft_GetPixelXY(x,y)` | Return the unscaled LC_Color, or black outside the canvas. |
| `LightCraft_Fill(r,g,b)` | Replace all 64 logical pixels. |
| `LightCraft_Clear()` | Fill with black. |
| `LightCraft_Show()` | Map and scale the canvas, then transmit one frame. |

```c
LightCraft_SetBrightness(30);
LightCraft_Fill(255, 0, 0);
LightCraft_SetPixelXY(3, 4, 0, 0, 255);
LightCraft_Show();
```

## Layout

| Call | Behavior |
| --- | --- |
| `LightCraft_SetRotation(degrees)` | Clockwise unsigned multiples of 90, wrapped at 360. Other angles leave the setting unchanged. |
| `LightCraft_SetSerpentine(enabled)` | Defaults to `false` after initialization. Call `LightCraft_SetSerpentine(true)` after `LightCraft_Init()` to reverse odd physical rows. |
| `LightCraft_Index(x,y)` | Return the physical index (0–63) or −1 outside the canvas. The [default mapping](Matrix_Mapping.md) uses `8 * y + x`. |

The constants LC_WIDTH, LC_HEIGHT and LC_COUNT are 8, 8 and 64 respectively.

## Colors and graphics

LC_Color contains three uint8_t fields named r, g and b. Each color helper returns an LC_Color.

| Call | Behavior |
| --- | --- |
| `LightCraft_RGB(r,g,b)` | Construct an RGB color. |
| `LightCraft_HSV(h,s,v)` | Convert byte hue, saturation and value to RGB. Hue 0 is red. Saturation 0 produces gray. |
| `LightCraft_Gradient(a,b,amount)` | Interpolate RGB channels, from a at 0 to b at 255. |
| `LightCraft_DrawChar(x,y,ch,color)` | Draw a transparent 5×7 glyph at its top-left coordinate. |
| `LightCraft_DrawText(x,y,text,color)` | Draw a null-terminated string with six-column spacing. Negative coordinates clip at the edges. |

The font supports A–Z, digits, space, !, ?, period and hyphen. Lowercase maps to uppercase. Unsupported bytes render as question marks.

## Effects

Each call replaces the canvas. Follow with `LightCraft_Show()`. See [Animations](Animations.md) for timing.

- `LightCraft_Rainbow(phase)` uses a byte hue offset.
- `LightCraft_Breathe(color,phase)` uses a byte fade position.
- `LightCraft_Chase(color,step)` moves the head by an unsigned number of pixels.
- `LightCraft_Checker(a,b,phase)` selects the arrangement by phase parity.

## Low-level output

`WS2812B_Init()` configures SPI0 MOSI on PA14. `WS2812B_Send(pixels)` takes 64 LC_Color entries in physical order and bypasses canvas brightness and mapping. Reserve SPI0 for this driver.

At 60 MHz divided by 9, each SPI clock takes 150 ns. Each WS2812B bit uses eight clocks. The 2176-byte DMA buffer includes 320 zero bytes before and after the GRB stream. Nominal transfer time is 2.6112 ms plus CPU preparation. The call waits for completion.
