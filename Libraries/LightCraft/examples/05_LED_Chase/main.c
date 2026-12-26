#include <CH58x_common.h>
#include "lightcraft.h"

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    LightCraft_Init();
    LightCraft_SetBrightness(10);
    for (unsigned step = 0; ; ++step) {
        LightCraft_Chase(LightCraft_RGB(255, 100, 0), step);
        LightCraft_Show();
        DelayMs(65);
    }
}
