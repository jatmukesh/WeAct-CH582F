#include "animation_manager.h"
#include <string.h>
#ifndef HOST_TEST
#include <CH58x_common.h>

// The bundled library normally waits for SPI completion. Link-wrap that one
// SDK call here so TMOS can service BLE during the 2.61 ms wire transfer.
static bool transmitting;
void __wrap_SPI0_MasterDMATrans(uint8_t *data, uint16_t length)
{
    R8_SPI0_CTRL_MOD &= ~RB_SPI_FIFO_DIR;
    R16_SPI0_DMA_BEG = (uint32_t)data;
    R16_SPI0_DMA_END = (uint32_t)(data + length);
    R16_SPI0_TOTAL_CNT = length;
    R8_SPI0_INT_FLAG = RB_SPI_IF_CNT_END | RB_SPI_IF_DMA_END;
    transmitting = true;
    R8_SPI0_CTRL_CFG |= RB_SPI_DMA_ENABLE;
}
#endif

Studio studio = {.power = true, .playing = true, .brightness = 75, .speed = 50,
                 .color = {190,250,120}, .text = "LIGHTCRAFT"};
static unsigned step, elapsed;
static bool dirty = true;

void animation_changed(bool restart)
{
    if (restart) step = elapsed = 0;
    dirty = true;
}

static void paint(int i, LC_Color c)
{
    LightCraft_SetPixelXY(i % 8, i / 8, c.r, c.g, c.b);
}

static unsigned noise(unsigned n)
{
    n = (n ^ (n >> 16)) * 0x45d9f3bu;
    return (n ^ (n >> 16)) & 255;
}

static void draw(void)
{
    LC_Color c = studio.color, black = {0,0,0};
    LightCraft_Clear();
    if (!studio.power) return;
    switch (studio.effect) {
    case 0: LightCraft_Fill(c.r,c.g,c.b); break;
    case 1: LightCraft_Rainbow(step*4); break;
    case 2: LightCraft_Breathe(c,step*4); break;
    case 3: LightCraft_Chase(c,step); break;
    case 4:
        for (int i=0; i<64; ++i) if ((step%128 + 128 - i)%128 < 64) paint(i,c);
        break;
    case 5:
        c = LightCraft_HSV(step*4,255,255);
        LightCraft_Fill(c.r,c.g,c.b);
        break;
    case 6:
        for (int i=0; i<64; ++i) if (noise(step*64+i) < 35) paint(i,c);
        break;
    case 7:
        for (int i=0; i<64; ++i) {
            int heat = (i/8)*29 + (int)(noise(step*64+i)%117) - 44;
            if (heat > 0) paint(i,LightCraft_RGB(heat>127?255:heat*2,
                                   heat>90?(heat-90)*3/2:0,heat>225?heat-225:0));
        }
        break;
    case 8:
        for (int i=0; i<64; ++i) {
            unsigned age = (step + (i%8)*7 - i/8) & 15;
            if (age < 6) paint(i,LightCraft_Gradient(c,black,age*46));
        }
        break;
    case 9: {
        unsigned beat = step%24;
        unsigned strength = beat<4 ? 255-60*beat : beat>=6 && beat<10 ? 200-45*(beat-6) : 12;
        c = LightCraft_Gradient(black,c,strength);
        LightCraft_Fill(c.r,c.g,c.b);
        break;
    }
    case 10:
        LightCraft_DrawText(7-(int)(step%(8+6*strlen(studio.text))),0,studio.text,c);
        break;
    case 11:
        for (int i=0; i<64; ++i) paint(i,studio.art[i]);
        break;
    }
}

void animation_tick(void)
{
#ifndef HOST_TEST
    // Protect the single DMA buffer from being rewritten while in use.
    if (transmitting) {
        if (!(R8_SPI0_INT_FLAG & RB_SPI_IF_CNT_END)) return;
        R8_SPI0_CTRL_CFG &= ~RB_SPI_DMA_ENABLE;
        transmitting = false;
    }
#endif
    if (studio.power && studio.playing && studio.effect > 0 && studio.effect < 11) {
        elapsed += FRAME_MS;
        unsigned interval = 220 - 2*studio.speed;
        if (elapsed >= interval) {
            elapsed -= interval;
            ++step;
            dirty = true;
        }
    }
    if (!dirty) return;
    dirty = false;
    LightCraft_SetBrightness((studio.brightness * MAX_OUTPUT + 50) / 100);
    draw();
    LightCraft_Show();
}

