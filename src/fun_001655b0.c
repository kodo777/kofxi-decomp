#include "symbols.h"

extern int actor_getMoveCancelClass(unsigned short a, unsigned char b, unsigned short c, unsigned short d, unsigned int e);

/* actor_checkCmdStateConditions 0x1655B0, 896 bytes */
/* desc: Command check that tests the entry's condition bits against the actor's contact state, move attribute and play settings. */
int actor_checkCmdStateConditions(char *a, char *b)
{
    unsigned char r;
    unsigned short f;
    unsigned int v;

    r = actor_getMoveCancelClass(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7),
                     *(unsigned short *)(a + 0xec), *(unsigned short *)b, *(unsigned int *)(a + 0xf8));
    f = *(unsigned short *)(b + 0x1c);
    if ((f & 1) && !(r & 1)) return 0;
    if ((f & 2) && !(r & 2)) return 0;
    if ((f & 4) && !(g_9ba20c & 0x20000000) && g_settings.playStyle == 0 && (g_gameMode != 8 || g_practice.o6 != 3)) {
        v = *(int *)(a + 0xdc);
        if (((v & 0x30) >> 4) != g_sides[(v & 0xc) >> 2].b01) return 0;
    }
    if (f & 8) {
        v = *(int *)(a + 0x494);
        if (!(v & 0x20000) || !(v & 0x80000) || !(v & 0x08000000)) return 0;
    }
    if (f & 0x10) {
        v = *(int *)(a + 0x494);
        if (!(v & 0x20000) || (v & 0x80000) || (v & 0x100000) || (v & 0x200000) || !(v & 0x08000000)) return 0;
    }
    if (f & 0x20) {
        v = *(int *)(a + 0x494);
        if (!(v & 0x20000) || !(v & 0x80000) || (v & 0x08000000)) return 0;
    }
    if (f & 0x40) {
        v = *(int *)(a + 0x494);
        if (!(v & 0x20000) || (v & 0x80000) || (v & 0x100000) || (v & 0x200000) || (v & 0x08000000)) return 0;
    }
    if (f & 0x80) {
        if (*(unsigned char *)(b + 0x2a) & 2) {
            if (actor_hasMoveAttrAllowFlag(a, *(unsigned short *)b, 1) == 0) return 0;
        } else {
            if (actor_hasMoveAttrAllowFlag(a, *(unsigned short *)b, 0) == 0) return 0;
        }
    }
    f = *(unsigned short *)(b + 0x1c);
    if ((f & 0x200) && !(*(unsigned char *)(a + 0xfc) & 0x20)) return 0;
    if ((f & 0x400) && (*(unsigned char *)(a + 0xfc) & 0x20)) return 0;
    if ((f & 0x800) && !(*(int *)(a + 0xdc) & 0x200)) return 0;
    return 1;
}
