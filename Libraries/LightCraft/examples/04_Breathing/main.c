#include <CH58x_common.h>
#include "lightcraft.h"

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    LightCraft_Init();
    LightCraft_SetBrightness(10);
    LC_Color aqua = LightCraft_RGB(0, 200, 255);
    for (uint8_t phase = 0; ; ++phase) {
        LightCraft_Breathe(aqua, phase);
        LightCraft_Show();
        DelayMs(12);
    }
}
