#include "HAL.h"
#include "lightcraft.h"
#include "ble_peripheral.h"

__attribute__((aligned(4))) uint32_t MEM_BUF[BLE_MEMHEAP_SIZE / 4];

__HIGH_CODE __attribute__((noinline))
static void scheduler(void)
{
    for (;;) TMOS_SystemProcess();
}

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    LightCraft_Init();
    CH58X_BLEInit();
    HAL_Init();
    peripheral_init();
    scheduler();
}
