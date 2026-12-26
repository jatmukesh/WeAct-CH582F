#include <CH58x_common.h>
#include "lightcraft.h"

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    LightCraft_Init();
    LightCraft_SetBrightness(10);
    for (;;) {
        for (int i = 0; i < 3; ++i) {
            LightCraft_Fill(i == 0 ? 255 : 0, i == 1 ? 255 : 0, i == 2 ? 255 : 0);
            LightCraft_Show();
            DelayMs(1000);
        }
    }
}
