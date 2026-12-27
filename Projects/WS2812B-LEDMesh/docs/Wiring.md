# Wiring

![Wiring diagram](../images/wiring.svg)

Disconnect power before wiring. Use a regulated 5 V supply and wiring rated for the maximum current specified by your panel manufacturer. Power the CH582F separately over USB. Leave the two positive rails separate.

| From | To |
| --- | --- |
| CH582F PA14 (SPI0 MOSI) | 74AHCT125 input 1A |
| Buffer 1Y | 330 Ω resistor near panel DIN, then DIN |
| External +5 V | Buffer VCC and matrix +5 V |
| External negative | Board, buffer and panel grounds, plus active-low buffer 1OE |

Follow the buffer package pinout. Disable unused outputs and give unused inputs defined levels. Add 100 nF across buffer power and 1000 µF rated at least 6.3 V across panel power, observing polarity. Avoid driving DIN while the panel is unpowered. See [Adafruit's wiring guidance](https://learn.adafruit.com/adafruit-neopixel-uberguide/best-practices).

Use DIN at the first pixel. Leave DOUT and SPI clock disconnected. Logical (0,0) is top left. Every row runs left to right. The second row starts with LED 9 on the left and ends with LED 16 on the right. For a zigzag panel, change the call in src/main.c to `LightCraft_SetSerpentine(true)`. For rotation use `LightCraft_SetRotation(90)`, 180 or 270. Rebuild after a mapping change.
