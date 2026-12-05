#include "symbols.h"
#include "scene.h"

/* side_getShiftTarget 0x18A9F0, 352 bytes */
/* desc: Returns the member to shift to if the actor may change characters now, else 0xFF. */
int side_getShiftTarget(Actor *a0, int a1)
{
    int idx;

    if (g_settings.playStyle != 0) {
        return 0xFF;
    }
    if (g_gameMode == 8 && g_9e95c0 == 9) {
        return 0xFF;
    }
    idx = ((unsigned)(a0->id & 0xC) >> 2) & 0xFF;
    if (a0->restrictFlags & 0x2000000) {
        return 0xFF;
    }
    if (a0->restrictFlags & 0x20000000) {
        return 0xFF;
    }
    if (g_1d4d918 & 0x10100) {
        return 0xFF;
    }
    if (a0->activationReqBits & 0xC0) {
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
    if (a0->frameActionBits & 8) {
        return side_getShiftMember(idx, a1);
    }
    return 0xFF;
}
