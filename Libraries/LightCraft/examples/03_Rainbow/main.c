#include <CH58x_common.h>
#include "lightcraft.h"

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    LightCraft_Init();
    LightCraft_SetBrightness(10);
    for (uint8_t phase = 0; ; phase += 2) {
        LightCraft_Rainbow(phase);
        LightCraft_Show();
        DelayMs(25);
    }
}
