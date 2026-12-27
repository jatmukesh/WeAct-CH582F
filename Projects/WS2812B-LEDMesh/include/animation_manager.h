#pragma once
#include "lightcraft.h"
#include "config.h"

typedef struct {
    bool power, playing;
    uint8_t brightness, speed, effect;
    LC_Color color, art[LC_COUNT];
    char text[MAX_TEXT + 1];
} Studio;
extern Studio studio;
void animation_changed(bool restart);
void animation_tick(void);
