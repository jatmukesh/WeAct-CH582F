# Animations

Each effect renders one frame into the logical canvas. Your loop advances time. Show transmits the frame and blocks until SPI0 finishes. DelayMs in the demos sets the pause between frames.

```c
for (uint8_t phase = 0; ; phase += 2) {
    LightCraft_Rainbow(phase);
    LightCraft_Show();
    DelayMs(25);
}
```

At this step size the hue repeats after 128 frames. Smaller delays speed up motion. Increasing the phase increment skips intermediate colors.

| Effect | Motion |
| --- | --- |
| Rainbow | Diagonal hue field, 256 phases |
| Breathe | Quadratic fade from black to full color at phases 127–128 and back to black at 255 |
| Chase | Six pixels move in a snake path, one step per pixel, repeating every 64 steps |
| Checker | Adjacent squares swap colors on odd phases |

For scrolling text, clear each frame, draw at a decreasing X coordinate and call Show. Each character advances six columns. Example 07 starts at X = 8 and scrolls the last character fully off screen.

For persistent trails, read each pixel with GetPixelXY and halve its RGB components before drawing the new head. Example 08 uses this technique without allocating another canvas.
