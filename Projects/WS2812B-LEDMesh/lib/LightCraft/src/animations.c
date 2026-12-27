#include "lightcraft.h"

static void paint(int x, int y, LC_Color c)
{
    LightCraft_SetPixelXY(x, y, c.r, c.g, c.b);
}

void LightCraft_Rainbow(uint8_t phase)
{
    for (int y = 0; y < LC_HEIGHT; ++y)
        for (int x = 0; x < LC_WIDTH; ++x)
            paint(x, y, LightCraft_HSV(phase + 24*x + 8*y, 255, 255));
}

void LightCraft_Breathe(LC_Color color, uint8_t phase)
{
    unsigned t = phase < 128 ? phase : 255 - phase;
    // Quadratic easing gives a slower transition near black.
    LC_Color c = LightCraft_Gradient(LightCraft_RGB(0, 0, 0), color,
                                     (t*t*255u + 8064u) / 16129u);
    LightCraft_Fill(c.r, c.g, c.b);
}

void LightCraft_Chase(LC_Color color, unsigned step)
{
    LightCraft_Clear();
    for (unsigned i = 0; i < 6; ++i) {
        unsigned p = (step + LC_COUNT - i) % LC_COUNT;
        int y = p / LC_WIDTH, x = p % LC_WIDTH;
        paint((y & 1) ? 7-x : x, y,
              LightCraft_Gradient(color, LightCraft_RGB(0, 0, 0), i * 45));
    }
}

void LightCraft_Checker(LC_Color a, LC_Color b, unsigned phase)
{
    for (int y = 0; y < LC_HEIGHT; ++y)
        for (int x = 0; x < LC_WIDTH; ++x)
            paint(x, y, ((x + y + phase) & 1) ? b : a);
}
