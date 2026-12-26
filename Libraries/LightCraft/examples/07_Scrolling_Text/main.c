#include <CH58x_common.h>
#include "lightcraft.h"

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    LightCraft_Init();
    LightCraft_SetBrightness(10);
    const char message[] = "LIGHTCRAFT 582!";
    for (;;) {
        for (int x = LC_WIDTH; x > -6 * (int)(sizeof message - 1); --x) {
            LightCraft_Clear();
            LightCraft_DrawText(x, 0, message, LightCraft_RGB(80, 255, 180));
            LightCraft_Show();
            DelayMs(95);
        }
    }
}
