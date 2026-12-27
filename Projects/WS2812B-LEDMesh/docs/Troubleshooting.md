# Troubleshooting

| Symptom | Check |
| --- | --- |
| Platform missing | Install the community platform from the README in the same PlatformIO environment. Build from the project root. |
| Linker cannot find CH58xBLE | Verify src/vendor/LIBCH58xBLE.a is present. Use the matching headers and supplied platformio.ini. |
| ISP finds no device | Use a USB data cable, repeat the BOOT connection sequence, check the WCH driver and close other ISP tools. |
| No connection chooser | Use localhost or HTTPS in a Web Bluetooth capable browser. Check Bluetooth permissions. Simulation remains available without BLE. |
| Board missing | Reset outside BOOT, disconnect any other client and look for LightCraft. A single red corner on boot indicates service registration failed. |
| Write failure | Reconnect to resend the current design. For a custom client, check the fragment index, last flag and field limits. |
| No light | Check power, brightness, DIN direction, common ground, buffer enable and PA14. A paused effect can freeze on a dark frame. Try Solid. |
| Flicker or wrong orientation | Verify panel power and data wiring, 60 MHz clock and [row mapping](Wiring.md). |
| Preview and board drift | Animation clocks run independently. Select the effect again to restart it. |
