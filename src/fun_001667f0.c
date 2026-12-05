#include "symbols.h"
#include "challenge.h"

/* actor_isMoveSealed 0x1667F0, 944 bytes */
/* desc: Returns whether the move's attribute class is disabled for the actor and no allow flag overrides it. */
int actor_isMoveSealed(Actor *a, unsigned short b, unsigned short c, unsigned char d)
{
    unsigned char k = actor_getAnimAttrType(a->charId, a->animScriptSet, b) & 0xf0;
    if (g_gameMode == 7) {
        if ((((a->id) & 0xc) >> 2) == g_9e9720) {
            a->restrictFlags |= g_challenge.b44;
            if (g_challenge.b0b != 0) {
                a->restrictFlags &= ~1;
            }
        }
    }
    switch (k) {
    case 0:
        if (a->restrictFlags & 1) {
            if (g_gameMode == 7 && g_challenge.b0b == 0) {
                if (b != 0 && b != 4 && b != 6) return 1;
            } else {
                return 1;
            }
        }
        break;
    case 0x10:
        if (a->restrictFlags & 2) return 1;
        break;
    case 0x20:
        if (a->restrictFlags & 4) {
            if (g_gameMode == 7 && g_challenge.b0b == 0 && g_challenge.b00 == 1 && a->b3df != 0) {
                if (b != 0xb0 && b != 0x5e && b != 0xb1 && b != 0x61) return 1;
            } else {
                return 1;
            }
        }
        break;
    case 0x30:
        if (a->restrictFlags & 8) return 1;
        break;
    case 0x40:
        if (a->restrictFlags & 0x10) return 1;
        break;
    case 0x50:
        if (a->restrictFlags & 0x20) return 1;
        break;
    case 0x60:
        if (a->restrictFlags & 0x40) return 1;
        break;
    }
    if (d & 2) {
        if (a->animFrameBits & 0x20) return 0;
    } else {
        if (c & 0x7800) switch (k) {
        case 0: if (a->cancelAllowBits & 1) return 0; break;
        case 0x10: if (a->cancelAllowBits & 2) return 0; break;
        case 0x20: if (a->cancelAllowBits & 4) return 0; break;
        case 0x30: if (a->cancelAllowBits & 8) return 0; break;
        case 0x40: if (a->cancelAllowBits & 0x10) return 0; break;
        case 0x50: if (a->cancelAllowBits & 0x20) return 0; break;
        case 0x60: if (a->cancelAllowBits & 0x40) return 0; break;
        case 0x70: if (a->cancelAllowBits & 0x80) return 0; break;
        } else return 0;
    }
    return 1;
}
