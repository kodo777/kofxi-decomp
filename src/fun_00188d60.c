#include "symbols.h"
#include "challenge.h"
extern unsigned short pad_getSlotInput(int a, int b);
extern int actor_needsWallJumpFlip(char *p, short idx);
extern int actor_needsTurnAround(char *p);

/* actor_checkWallJump 0x188D60, 480 bytes */
/* desc: Returns move 36 when the actor is at a screen edge and the pad holds the up diagonal away from it, otherwise -1. */
int actor_checkWallJump(char *p)
{
    short r;
    unsigned short a = 5;
    unsigned short b = 9;
    unsigned short c = 0;

    if (!(*(volatile unsigned int *)(p + 0x49c) & 0x8000100)) {
        c = pad_getSlotInput(actor_getPadSlot(*(int *)(p + 0xdc)), 1);
    }
    if (*(volatile unsigned int *)(p + 0x49c) & 0x8000100) return -1;
    if (*(unsigned int *)(p + 0x494) & 1) return -1;
    if (g_gameMode == 7) {
        if (((*(unsigned int *)(p + 0xdc) & 0xc) >> 2) == g_9e9720) {
            if (g_challenge.b00 < 2) return -1;
        }
    }
    if ((signed char)actor_isWallJumpBlocked(p)) return -1;
    r = cam_getEdgeSide((short *)p);
    if (r == 0) return -1;
    if (*(short *)(p + 2) > 0x260) return -1;
    if (!(*(unsigned char *)(p + 0x8c) & 2)) {
        a = 9;
        b = 5;
    }
    if (r == -1) {
        unsigned short t = a;
        a = b;
        b = t;
    }
    if (actor_needsTurnAround(p)) a = b;
    if (c != a) return -1;
    if ((signed char)actor_needsWallJumpFlip(p, r)) {
        *(unsigned char *)(p + 0x8c) ^= 2;
    }
    return 0x24;
}
