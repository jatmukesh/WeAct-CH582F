#include <CH58x_common.h>
#include "lightcraft.h"

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    LightCraft_Init();
    LightCraft_SetBrightness(10);
    LC_Color blue = LightCraft_RGB(0, 40, 255);
    LC_Color gold = LightCraft_RGB(255, 160, 0);
    for (unsigned phase = 0; ; ++phase) {
        LightCraft_Checker(blue, gold, phase);
        LightCraft_Show();
        DelayMs(900);
        LightCraft_Clear();
        for (int i = 0; i < LC_WIDTH; ++i) {
            LightCraft_SetPixelXY(i, i, 255, 0, 0);
            LightCraft_SetPixelXY(7-i, i, 0, 255, 0);
        }
        LightCraft_Show();
        DelayMs(900);
    }
}
