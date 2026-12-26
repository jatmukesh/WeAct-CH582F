#ifndef LIGHTCRAFT_MATRIX_H
#define LIGHTCRAFT_MATRIX_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { LC_WIDTH = 8, LC_HEIGHT = 8, LC_COUNT = 64 };
void LightCraft_SetRotation(unsigned degrees);
void LightCraft_SetSerpentine(bool enabled);
int LightCraft_Index(int x, int y);

#ifdef __cplusplus
}
#endif
#endif
