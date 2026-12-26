#ifndef LIGHTCRAFT_LIGHTCRAFT_H
#define LIGHTCRAFT_LIGHTCRAFT_H
#include "ws2812b.h"
#include "animations.h"
#include "fonts.h"

#ifdef __cplusplus
extern "C" {
#endif

void LightCraft_Init(void);
void LightCraft_SetBrightness(uint8_t level);
void LightCraft_SetPixelXY(int x, int y, uint8_t r, uint8_t g, uint8_t b);
LC_Color LightCraft_GetPixelXY(int x, int y);
void LightCraft_Fill(uint8_t r, uint8_t g, uint8_t b);
void LightCraft_Clear(void);
void LightCraft_Show(void);

#ifdef __cplusplus
}
#endif
#endif
