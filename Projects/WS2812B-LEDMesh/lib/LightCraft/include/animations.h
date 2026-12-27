#ifndef LIGHTCRAFT_ANIMATIONS_H
#define LIGHTCRAFT_ANIMATIONS_H
#include "colors.h"

#ifdef __cplusplus
extern "C" {
#endif

void LightCraft_Rainbow(uint8_t phase);
void LightCraft_Breathe(LC_Color color, uint8_t phase);
void LightCraft_Chase(LC_Color color, unsigned step);
void LightCraft_Checker(LC_Color a, LC_Color b, unsigned phase);

#ifdef __cplusplus
}
#endif
#endif
