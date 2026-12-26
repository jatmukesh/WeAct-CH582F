# Matrix mapping

The logical origin is the top left. X increases rightward and Y downward. The first LED is index 0. With default serpentine wiring the first row runs left to right.

```text
 0  1  2  3  4  5  6  7
15 14 13 12 11 10  9  8
16 17 18 19 20 21 22 23
31 30 29 28 27 26 25 24
32 33 34 35 36 37 38 39
47 46 45 44 43 42 41 40
48 49 50 51 52 53 54 55
63 62 61 60 59 58 57 56
```

Use `LightCraft_SetSerpentine(false)` for rows that all run left to right. In that layout, index = 8 × y + x.

Call `LightCraft_SetRotation(90)` after initialization to rotate the image clockwise. Rotation happens before odd physical rows are reversed. A logical top-left pixel moves to the top right at 90°, bottom right at 180° and bottom left at 270°. Call Show after changing the layout.

For a quick orientation test, set (0,0) red, (7,0) green and (0,7) blue. Check the corners and use the scrolling text demo to spot reversed rows. Mirrored wiring may require physically reorienting the panel or adapting matrix.c.
