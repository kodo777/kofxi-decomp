#include "symbols.h"
extern int actor_checkHyperJumpInput(char *a);
extern int actor_checkCommandList(char *a, int b, int c, int d);
extern void actor_loadJumpVelocity(int, unsigned char, unsigned short, Actor *);

extern int g_362d50[][3];
extern int g_362d90[][3];

/* actor_checkCommandsState20 0x1690A0, 368 bytes */
/* desc: Command check for state bit 0x20 (apparently jump startup) that, on a match, loads the jump velocity and starts the jump
 * afterimage. */
unsigned short actor_checkCommandsState20(char *p)
{
    unsigned short r;
    unsigned short f;
    unsigned char idx;

    if (*(unsigned int *)(p + 0x498) & 0x20) {
        return 0xffff;
    }
    f = pad_getSlotButtonsAndDir(actor_getPadSlot(*(int *)(p + 0xdc)));
    idx = actor_getHorizontalMoveIndex(p);
    actor_checkHyperJumpInput(p);
    if (*(unsigned int *)(p + 0x48c) & 0x380000) {
        *(unsigned int *)(p + 0x498) |= 2;
    }
    if (*(unsigned int *)(p + 0x498) & 2) {
        if (f & 1) {
            f = 3;
        } else {
            f = 2;
        }
    } else if (f & 1) {
        f = 0;
    } else if (f & 2) {
        f = 0;
    } else {
        f = 1;
    }
    r = actor_checkCommandList(p, g_362d50[(unsigned char)f][idx], g_362d90[(unsigned char)f][idx], 0);
    if (r != 0xffff) {
        actor_loadJumpVelocity(*(unsigned short *)(p + 0xea), idx, f, (Actor *)p);
        actor_startJumpAfterimage(p);
    }
    *(unsigned int *)(p + 0x498) &= ~2;
    return r;
}
