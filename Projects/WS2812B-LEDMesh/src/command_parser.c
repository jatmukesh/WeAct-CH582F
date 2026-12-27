#include "command_parser.h"
#include "animation_manager.h"
#include <string.h>

static uint8_t buffer[MAX_COMMAND + 1];
static unsigned used, next;

void parser_reset(void)
{
    used = next = 0;
}

// Strict unsigned decimal fields. Do not mutate state until every field passes.
static bool fields(const char *s, unsigned count, uint8_t *values)
{
    for (unsigned i = 0; i < count; ++i) {
        unsigned value = 0, digits = 0;
        while (*s >= '0' && *s <= '9') {
            value = 10 * value + (*s++ - '0');
            if (++digits > 3 || value > 255) return false;
        }
        if (!digits || *s != (i + 1 == count ? 0 : ',')) return false;
        values[i] = value;
        ++s;
    }
    return true;
}

static bool apply(void)
{
    char *s = (char *)buffer;
    uint8_t v[5];
    bool restart = false;
    if (used == MAX_COMMAND && !memcmp(s, "ART:", 4)) {
        for (int i = 0; i < LC_COUNT; ++i) {
            uint8_t *p = buffer + 4 + i*3;
            studio.art[i] = LightCraft_RGB(p[0], p[1], p[2]);
        }
        studio.effect = 11;
    } else {
        for (unsigned i = 0; i < used; ++i)
            if (buffer[i] < 32 || buffer[i] > 126) return false;
        buffer[used] = 0;
        if (!strcmp(s, "ON")) studio.power = true;
        else if (!strcmp(s, "OFF")) studio.power = false;
        else if (!strcmp(s, "PLAY")) studio.playing = true;
        else if (!strcmp(s, "PAUSE")) studio.playing = false;
        else if (!strcmp(s, "CLEAR")) {
            memset(studio.art, 0, sizeof studio.art);
            studio.effect = 11;
        } else if (!strncmp(s, "COLOR:", 6) && fields(s+6, 3, v)) {
            studio.color = LightCraft_RGB(v[0], v[1], v[2]);
        } else if (!strncmp(s, "BRIGHTNESS:", 11) && fields(s+11, 1, v) && v[0] <= 100) {
            studio.brightness = v[0];
        } else if (!strncmp(s, "SPEED:", 6) && fields(s+6, 1, v) && v[0] <= 100) {
            studio.speed = v[0];
        } else if (!strncmp(s, "EFFECT:", 7) && fields(s+7, 1, v) && v[0] < 12) {
            studio.effect = v[0];
            restart = true;
        } else if (!strncmp(s, "PIXEL:", 6) && fields(s+6, 5, v) && v[0] < 8 && v[1] < 8) {
            studio.art[v[1]*8 + v[0]] = LightCraft_RGB(v[2], v[3], v[4]);
            studio.effect = 11;
        } else if (!strncmp(s, "TEXT:", 5) && used > 5 && used <= 5 + MAX_TEXT) {
            memcpy(studio.text, s+5, used-4);
            studio.effect = 10;
            restart = true;
        } else return false;
    }
    animation_changed(restart);
    return true;
}

bool parser_feed(const uint8_t *packet, unsigned length)
{
    if (!packet || length < 2 || length > 20) goto invalid;
    unsigned index = packet[0] & 0x7f;
    bool final = (packet[0] & 0x80) != 0;
    if (index == 0) parser_reset();
    if (index != next || used + length - 1 > MAX_COMMAND || (!final && length != 20))
        goto invalid;
    memcpy(buffer + used, packet + 1, length - 1);
    used += length - 1;
    ++next;
    if (!final) return true;
    bool ok = apply();
    parser_reset();
    return ok;
invalid:
    parser_reset();
    return false;
}
