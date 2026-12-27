# LightCraft GATT protocol v1

| Field | Value |
| --- | --- |
| Advertised name | LightCraft |
| Primary service | 77320101-9c12-48db-8c60-0d64b1d31001 |
| Control characteristic | 77320102-9c12-48db-8c60-0d64b1d31001 |
| Operation | Write with response, offset zero, one client |

## Framing

Send one command at a time. Each write contains a one-byte header and 1–19 payload bytes. Bits 0–6 of the header hold the zero-based fragment index. Set bit 7 on the final fragment. Every nonfinal fragment must carry exactly 19 payload bytes. Wait for each write response. Commands have no terminator. Index zero always starts over. The receiver accepts at most 196 assembled bytes. It clears incomplete state on errors and disconnect. Invalid fields and out-of-order writes are rejected. Only a validated final fragment changes state.

Example ON in hexadecimal is `80 4F 4E`. A 64-character TEXT command needs four writes with headers 00, 01, 02, 83. A full art frame needs eleven writes with headers 00 through 09 and 8A. The final art fragment carries six data bytes.

## Commands

ASCII names are uppercase. Numeric fields are unsigned decimal with one to three digits and no whitespace.

| Payload | Action |
| --- | --- |
| ON / OFF | Enable output or blank while retaining state |
| PLAY / PAUSE | Advance or freeze animation |
| COLOR:r,g,b | Set base color, each 0–255. Select EFFECT:0 to display it as a solid field. |
| BRIGHTNESS:n | 0–100 percent of the firmware cap |
| SPEED:n | 0–100, frame interval target 220−2n ms, quantized by the 20 ms task |
| EFFECT:id | Reset phase and select a mode |
| PIXEL:x,y,r,g,b | Set one logical art pixel, x and y 0–7, RGB 0–255. Select art mode. |
| TEXT:message | 1–64 printable ASCII bytes. Select scrolling text. |
| CLEAR | Empty the art buffer and select art mode |
| ART: followed by 192 raw bytes | Replace art in logical row order using RGB triples, including zero bytes. Select art mode. |

Mode IDs are 0 solid, 1 rainbow, 2 breathing, 3 chase, 4 color wipe, 5 rainbow cycle, 6 sparkle, 7 fire, 8 matrix rain, 9 heartbeat, 10 scrolling text and 11 custom art. After a paused mode send PLAY to resume motion.

The browser serializes writes, coalesces pending slider updates and resends the design on connection. Acknowledgements confirm acceptance. There is no LED sensor, notification stream, time synchronization or readback. The device keeps its last state until reset or a new command.
