# Wiring one 8×8 WS2812B panel

Disconnect power before wiring. Use a regulated 5 V supply rated for the panel's maximum current, with suitably rated wiring. Follow the panel manufacturer's power specification. Keep the CH582F powered by USB and the LED 5 V rail separate.

| Connection | Destination |
| --- | --- |
| Panel +5 V | External supply +5 V |
| Panel GND | Supply ground, board GND and buffer ground |
| PA14, SPI0 MOSI | 74AHCT125 channel input |
| Buffer VCC | External +5 V |
| Active-low output enable for that channel | GND |
| Buffer output | 330 Ω series resistor near the first pixel, then DIN |

Follow the buffer package pinout. Disable unused channels and tie unused inputs to a defined level. Add a 100 nF bypass capacitor at the buffer and a 1000 µF capacitor rated at least 6.3 V across panel power, observing polarity. See [Adafruit's NeoPixel wiring guidance](https://learn.adafruit.com/adafruit-neopixel-uberguide/best-practices).

Use the panel input marked DIN or DI. DOUT feeds a subsequent panel. Leave SPI clock disconnected from the panel. Avoid driving DIN while the panel is unpowered. Brightness is a software scale and cannot replace a correctly sized supply.

## Troubleshooting

- No light — verify DIN direction, shared ground, buffer enable and 5 V at the panel.
- Flicker — check supply voltage under load, shorten the data wire and verify the actual system clock is 60 MHz.
- Reversed rows — check [matrix mapping](Matrix_Mapping.md).
- Wrong colors — run 02_RGB_Test. The driver sends GRB, most significant bit first. Other byte orders require a driver change.
