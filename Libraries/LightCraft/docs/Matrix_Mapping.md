# Matrix mapping

The logical origin is the top left. X increases rightward and Y downward. The first LED is index 0. Each call to `LightCraft_Init()` resets rotation to 0° and disables serpentine mapping. Every row runs left to right, so `index = 8 * y + x`.

```text
 0  1  2  3  4  5  6  7
 8  9 10 11 12 13 14 15
16 17 18 19 20 21 22 23
24 25 26 27 28 29 30 31
32 33 34 35 36 37 38 39
40 41 42 43 44 45 46 47
48 49 50 51 52 53 54 55
56 57 58 59 60 61 62 63
```

For zigzag wiring, enable serpentine mapping **after** initialization.

```c
LightCraft_Init();
LightCraft_SetSerpentine(true);
```

At 0°, odd rows use `index = 8 * y + (7 - x)`. For example, row 1 runs from 15 on the left to 8 on the right. Even rows keep their original order.

Call `LightCraft_SetRotation(90)` after initialization to rotate the image clockwise. Rotation happens first. Only serpentine mode reverses odd physical rows. A logical top-left pixel moves to the top right at 90°, bottom right at 180° and bottom left at 270°. Call `LightCraft_Show()` after changing the layout.

For a quick orientation test, set (0,0) red, (7,0) green and (0,7) blue. Check the corners and use the scrolling text demo to spot reversed rows. Mirrored wiring may require physically reorienting the panel or adapting matrix.c.
