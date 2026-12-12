#include "symbols.h"

/* desc: Applies the pending delta at 0x4c4 to member guard gauge and sets flag 0x20 of 0x4f0 when it drops below zero. */
void actor_applyGuardGaugeDamage(char *p) {
    unsigned int v = *(unsigned int *)(p + 0xDC);
    char *q = (char *)g_sides + ((v & 0xC) >> 2) * 0x248 + ((v & 0x30) >> 4) * 0x20 + 0x14C;
    short d = *(short *)(p + 0x4C4);
    *(short *)(p + 0x4C4) = 0;
    if (d != 0 && !(g_1d4d918 & 0x10100) && (*(int *)(p + 0x494) & 0x200) && !(*(unsigned char *)(p + 0x4F0) & 0xA0)) {
        short t = *(short *)(q + 0xE) + d;
        *(short *)(q + 0xE) = t;
        if (t < 0) {
            *(short *)(q + 0xE) = 0;
            *(unsigned char *)(p + 0x4F0) |= 0x20;
        }
    }
}
