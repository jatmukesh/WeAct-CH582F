#include <CH58x_common.h>
#include "lightcraft.h"

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    LightCraft_Init();
    LightCraft_SetBrightness(10);
    LightCraft_Fill(255, 0, 0);
    LightCraft_Show();
    for (;;) { }
}
