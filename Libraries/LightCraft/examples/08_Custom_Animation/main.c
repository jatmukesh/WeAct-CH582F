#include <CH58x_common.h>
#include "lightcraft.h"

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    LightCraft_Init();
    LightCraft_SetBrightness(10);
    // A bouncing comet changes hue each time it hits a wall.
    int x = 0, y = 2, dx = 1, dy = 1;
    uint8_t hue = 0;
    for (;;) {
        for (int row = 0; row < LC_HEIGHT; ++row) {
            for (int col = 0; col < LC_WIDTH; ++col) {
                LC_Color last = LightCraft_GetPixelXY(col, row);
                LightCraft_SetPixelXY(col, row, last.r/2, last.g/2, last.b/2);
            }
        }
        LC_Color c = LightCraft_HSV(hue, 255, 255);
        LightCraft_SetPixelXY(x, y, c.r, c.g, c.b);
        LightCraft_Show();
        if (x + dx < 0 || x + dx >= LC_WIDTH) { dx = -dx; hue += 43; }
        if (y + dy < 0 || y + dy >= LC_HEIGHT) { dy = -dy; hue += 43; }
        x += dx;
        y += dy;
        DelayMs(85);
    }
}
