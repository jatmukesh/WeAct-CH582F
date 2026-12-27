#ifndef LIGHTCRAFT_WS2812B_H
#define LIGHTCRAFT_WS2812B_H
#include "colors.h"
#include "matrix.h"

#ifdef __cplusplus
extern "C" {
#endif

void WS2812B_Init(void);
void WS2812B_Send(const LC_Color pixels[LC_COUNT]);

#ifdef __cplusplus
}
#endif
#endif
