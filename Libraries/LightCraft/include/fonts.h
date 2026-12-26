#ifndef LIGHTCRAFT_FONTS_H
#define LIGHTCRAFT_FONTS_H
#include "colors.h"

#ifdef __cplusplus
extern "C" {
#endif

void LightCraft_DrawChar(int x, int y, char ch, LC_Color color);
void LightCraft_DrawText(int x, int y, const char *text, LC_Color color);

#ifdef __cplusplus
}
#endif
#endif
