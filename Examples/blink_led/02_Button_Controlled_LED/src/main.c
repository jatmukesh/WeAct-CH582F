#include <CH58x_common.h>

#define LED GPIO_Pin_8
#define BUTTON GPIO_Pin_4

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    GPIOA_SetBits(LED);
    GPIOA_ModeCfg(LED, GPIO_ModeOut_PP_5mA);
    GPIOA_ModeCfg(BUTTON, GPIO_ModeIN_PU);

    // Accept a transition only after 20 consecutive matching samples.
    unsigned pressed = 0, count = 0;
    for (;;) {
        DelayMs(1);
        unsigned sample = !GPIOA_ReadPortPin(BUTTON);
        if (sample == pressed) {
            count = 0;
        } else if (++count == 20) {
            pressed = sample;
            count = 0;
            if (pressed) GPIOA_ResetBits(LED);
            else GPIOA_SetBits(LED);
        }
    }
}
