#pragma once
#include <stdint.h>
#include <stdbool.h>
void parser_reset(void);
bool parser_feed(const uint8_t *packet, unsigned length);
