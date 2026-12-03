#include "symbols.h"

extern short D_00363EC0[];
extern short D_00363EC8[];
extern short D_00363ED0[];
extern short D_00363ED8[];
extern unsigned short pad_getSlotInput(int a, int b);
extern int actor_checkHyperJumpInput(void *p);
extern int actor_isAnimEnd(void *p);

/* actor_checkJumpStart 0x188710, 544 bytes */
/* desc: State check that, when the jump startup animation ends, picks the jump move from direction, held up and the jump tables. */
int actor_checkJumpStart(char *p)
{
    int s1;
    int r = 0;

    if (!(*(unsigned int *)(p + 0x49c) & 0x08000100)) {
        r = pad_getSlotInput(actor_getPadSlot(*(int *)(p + 0xdc)), 1);
    }
    if (*(unsigned int *)(p + 0x494) & 1) {
        return -1;
    }
    if ((char)actor_isJumpStartBlocked(p)) {
        return -1;
    }
    if (!(short)actor_isAnimEnd(p + 0x268)) {
        return -1;
    }
    s1 = 0;
    if (*(unsigned int *)(p + 0x48c) & 0x20000000) {
        s1 = 1;
    }
    if (*(unsigned int *)(p + 0x48c) & 0x40000000) {
        s1 = 2;
    }
    *(unsigned char *)(p + 0x264) += 1;
    *(unsigned int *)(p + 0x49c) |= 0x40000;
    actor_checkHyperJumpInput(p);
    if (*(unsigned int *)(p + 0x48c) & 0x380000) {
        unsigned short f = r;
        r = D_00363ED0[s1];
        if (f & 1) {
            r = D_00363ED8[s1];
        }
        *(unsigned int *)(p + 0x498) |= 2;
        actor_startJumpAfterimage(p);
        *(unsigned int *)(p + 0x498) &= ~2;
        return r;
    } else {
        unsigned short f = r;
        r = D_00363EC0[s1];
        if (f & 1) {
            if (*(unsigned int *)(p + 0x498) & 2) {
                r = D_00363ED8[s1];
                actor_startJumpAfterimage(p);
            }
            *(unsigned int *)(p + 0x498) &= ~2;
            return r;
        } else {
            r = D_00363EC8[s1];
            if (*(unsigned int *)(p + 0x498) & 2) {
                r = D_00363ED0[s1];
                actor_startJumpAfterimage(p);
            }
            *(unsigned int *)(p + 0x498) &= ~2;
            return r;
        }
    }
}
