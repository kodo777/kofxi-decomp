#include "symbols.h"
extern unsigned char pad_getHorizontalDirIndex(int a);
extern unsigned short actor_checkCommandList(char *a, int b, int c, int d);
extern void actor_loadJumpVelocity(unsigned short a, int b, unsigned char c, Actor *d);

extern int g_362d50[][3];
extern int g_362d90[][3];

#pragma push
#pragma opt_rebuildconditionals off
/* actor_checkCommandsFlag2000 0x168F40, 352 bytes */
/* desc: When flags490 bit 0x2000 is set, checks the command list chosen by jump-type state bits and direction, reloading jump
 * velocity on a match. */
int actor_checkCommandsFlag2000(Actor *a)
{
    unsigned char s2 = 0;
    int s1;
    int s0;
    unsigned int f = a->state;
    if (f & 0x80) {
        s2 = 0;
    } else if (f & 0x100) {
        s2 = 1;
    } else if (f & 0x200) {
        s2 = 2;
    } else if (f & 0x400) {
        s2 = 3;
    } else if (f & 0x800) {
        s2 = 4;
    }
    if (a->velY != 0) {
        s1 = (unsigned char)actor_getHorizontalMoveIndex(((char *)a));
    } else {
        s1 = (unsigned char)pad_getHorizontalDirIndex(pad_getSlotButtonsAndDir(actor_getPadSlot(a->id)));
    }
    s0 = (unsigned short)actor_checkCommandList(((char *)a), g_362d50[(unsigned char)s2][(unsigned char)s1], g_362d90[(unsigned char)s2][(unsigned char)s1], 0);
    if (a->velY == 0 && a->accelY == 0 && (unsigned short)s0 != 0xFFFF) {
        actor_loadJumpVelocity(a->charId, s1, s2, a);
    }
    return s0;
}
#pragma pop
