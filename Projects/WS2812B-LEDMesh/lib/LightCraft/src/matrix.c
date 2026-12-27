#include "matrix.h"

static unsigned rotation;
static bool serpentine = true;

void LightCraft_SetRotation(unsigned degrees)
{
    if (degrees % 90 == 0) rotation = degrees % 360;
}

void LightCraft_SetSerpentine(bool enabled)
{
    serpentine = enabled;
}

int LightCraft_Index(int x, int y)
{
    if ((unsigned)x >= LC_WIDTH || (unsigned)y >= LC_HEIGHT) return -1;
    int col = x, row = y;
    switch (rotation) {
    case 90:  col = 7 - y; row = x;     break;
    case 180: col = 7 - x; row = 7 - y; break;
    case 270: col = y;     row = 7 - x; break;
    }
    if (serpentine && (row & 1)) col = 7 - col;
    return row * LC_WIDTH + col;
}
