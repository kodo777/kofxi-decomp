#include "symbols.h"
#include "scene.h"

/* side_getCommandShiftTarget 0x18A7A0, 288 bytes */
/* desc: Returns the shift member for an actor if the checks made for its command-check caller (including i49c bit 0x400000) allow
 * it, else 0xFF. */
int side_getCommandShiftTarget(Actor *a0, int a1)
{
    int idx;

    if (g_settings.playStyle != 0) {
        return 0xFF;
    }
    if (g_gameMode == 8 && g_9e95c0 == 9) {
        return 0xFF;
    }
    idx = ((unsigned)(a0->id & 0xC) >> 2) & 0xFF;
    if (a0->restrictFlags & 0x400000) {
        return 0xFF;
    }
    if (g_1d4d918 & 0x10100) {
        return 0xFF;
    }
    if ((*((unsigned char *)&g_sides[0].b05 + (unsigned char)idx * 0x248)) == 1) {
        return 0xFF;
    }
    if (a0->flags490 & 0x2000) {
        return 0xFF;
    }
    if (a0->state & 0x76000) {
        return 0xFF;
    }
    return side_getShiftMember(idx, a1);
}
