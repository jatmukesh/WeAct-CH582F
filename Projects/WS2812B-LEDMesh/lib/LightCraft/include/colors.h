#ifndef LIGHTCRAFT_COLORS_H
#define LIGHTCRAFT_COLORS_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { uint8_t r, g, b; } LC_Color;
LC_Color LightCraft_RGB(uint8_t r, uint8_t g, uint8_t b);
LC_Color LightCraft_HSV(uint8_t hue, uint8_t saturation, uint8_t value);
LC_Color LightCraft_Gradient(LC_Color from, LC_Color to, uint8_t amount);

#ifdef __cplusplus
}
#endif
#endif
