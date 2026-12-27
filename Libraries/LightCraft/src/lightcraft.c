#include "lightcraft.h"

static LC_Color canvas[LC_HEIGHT][LC_WIDTH];
static uint8_t brightness;

void LightCraft_Init(void)
{
    LightCraft_SetRotation(0);
    LightCraft_SetSerpentine(false);    // Default zigzag mapping turned OFF
    LightCraft_SetBrightness(10);
    WS2812B_Init();
    LightCraft_Clear();
    LightCraft_Show();
}

void LightCraft_SetBrightness(uint8_t level)
{
    brightness = level;
}

static bool visible(int x, int y)
{
    return (unsigned)x < LC_WIDTH && (unsigned)y < LC_HEIGHT;
}

void LightCraft_SetPixelXY(int x, int y, uint8_t r, uint8_t g, uint8_t b)
{
    if (visible(x, y)) canvas[y][x] = LightCraft_RGB(r, g, b);
}

LC_Color LightCraft_GetPixelXY(int x, int y)
{
    return visible(x, y) ? canvas[y][x] : LightCraft_RGB(0, 0, 0);
}

void LightCraft_Fill(uint8_t r, uint8_t g, uint8_t b)
{
    for (int y = 0; y < LC_HEIGHT; ++y)
        for (int x = 0; x < LC_WIDTH; ++x)
            canvas[y][x] = LightCraft_RGB(r, g, b);
}

void LightCraft_Clear(void)
{
    LightCraft_Fill(0, 0, 0);
}

void LightCraft_Show(void)
{
    LC_Color wire[LC_COUNT];
    const LC_Color black = {0, 0, 0};
    // Apply brightness to a copy so dimming never destroys canvas colors.
    for (int y = 0; y < LC_HEIGHT; ++y)
        for (int x = 0; x < LC_WIDTH; ++x)
            wire[LightCraft_Index(x, y)] =
                LightCraft_Gradient(black, canvas[y][x], brightness);
    WS2812B_Send(wire);
}
