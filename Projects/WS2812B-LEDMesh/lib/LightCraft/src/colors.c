#include "colors.h"

LC_Color LightCraft_RGB(uint8_t r, uint8_t g, uint8_t b)
{
    return (LC_Color){r, g, b};
}

static uint8_t blend(uint8_t a, uint8_t b, unsigned t)
{
    return (a * (255 - t) + b * t + 127) / 255;
}

LC_Color LightCraft_Gradient(LC_Color a, LC_Color b, uint8_t amount)
{
    return LightCraft_RGB(blend(a.r, b.r, amount), blend(a.g, b.g, amount),
                          blend(a.b, b.b, amount));
}

LC_Color LightCraft_HSV(uint8_t hue, uint8_t saturation, uint8_t value)
{
    unsigned position = hue * 6u;
    unsigned fraction = position & 255;
    uint8_t low = blend(value, 0, saturation);
    uint8_t up = blend(low, value, fraction);
    uint8_t down = blend(value, low, fraction);
    switch (position >> 8) {
    case 0: return LightCraft_RGB(value, up, low);
    case 1: return LightCraft_RGB(down, value, low);
    case 2: return LightCraft_RGB(low, value, up);
    case 3: return LightCraft_RGB(low, down, value);
    case 4: return LightCraft_RGB(up, low, value);
    default: return LightCraft_RGB(value, low, down);
    }
}
