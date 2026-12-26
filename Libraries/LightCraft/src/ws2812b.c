#include "ws2812b.h"
#include <CH58x_common.h>

#if !defined(CH582) || FREQ_SYS != 60000000
#error LightCraft requires CH582F with FREQ_SYS set to 60000000
#endif

// One SPI byte per WS2812B bit at 60 MHz / 9. Each bit lasts 1.20 us.
// Leading and trailing zero bytes each hold DIN low for 384 us.
enum { RESET_BYTES = 320, DATA_BYTES = LC_COUNT * 24 };
static uint8_t frame[2 * RESET_BYTES + DATA_BYTES] __attribute__((aligned(4)));

void WS2812B_Init(void)
{
    GPIOA_ResetBits(GPIO_Pin_14);
    GPIOA_ModeCfg(GPIO_Pin_14, GPIO_ModeOut_PP_5mA);
    SPI0_MasterDefInit();
    SPI0_DataMode(Mode0_HighBitINFront);
    SPI0_CLKCfg(9);
}

static uint8_t *encode(uint8_t *out, uint8_t value)
{
    // Two high clocks for zero (300 ns), five for one (750 ns).
    for (unsigned mask = 0x80; mask; mask >>= 1)
        *out++ = (value & mask) ? 0xf8 : 0xc0;
    return out;
}

void WS2812B_Send(const LC_Color pixels[LC_COUNT])
{
    uint8_t *out = frame + RESET_BYTES;
    for (int i = 0; i < LC_COUNT; ++i) {
        out = encode(out, pixels[i].g);
        out = encode(out, pixels[i].r);
        out = encode(out, pixels[i].b);
    }
    SPI0_MasterDMATrans(frame, sizeof frame);
}
