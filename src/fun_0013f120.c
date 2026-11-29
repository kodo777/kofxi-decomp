#include "symbols.h"

extern char *side_getPointActor(unsigned o);
extern int side_countRemainingMembers(unsigned char side);

/* com_checkMemberCountCond 0x13F120, 576 bytes */
/* desc: Script condition on the current member order or either side's remaining member count. */
int com_checkMemberCountCond(int idx, char *o)
{
    char *p = side_getPointActor(*(unsigned *)(o + 0xdc));
    unsigned a;
    int k;
    if (p == 0) return 0;
    if (idx < 2) {
        if (idx != 0) a = (*(unsigned *)(p + 0xdc) & 0xc) >> 2;
        else a = (*(unsigned *)(o + 0xdc) & 0xc) >> 2;
        if (g_settings.playStyle == 0) {
            if (g_sides[a].b01 != g_sides[a].b03) {
                *(unsigned short *)(o + 0x234) |= 0x10;
                return 0;
            }
            *(unsigned short *)(o + 0x234) &= ~0x10;
            return 1;
        } else {
            *(unsigned short *)(o + 0x234) &= ~0x10;
            return 1;
        }
    }
    if (idx < 8) {
        a = (*(unsigned *)(o + 0xdc) & 0xc) >> 2;
        k = idx - 2;
    } else {
        a = (*(unsigned *)(p + 0xdc) & 0xc) >> 2;
        k = idx - 8;
    }
    switch (k) {
    case 0:
        if (side_countRemainingMembers(a) < 3) { *(unsigned short *)(o + 0x234) |= 0x20; return 0; }
        break;
    case 1:
        if (side_countRemainingMembers(a) < 2) { *(unsigned short *)(o + 0x234) |= 0x20; return 0; }
        break;
    case 2:
        if (side_countRemainingMembers(a) < 2) { *(unsigned short *)(o + 0x234) |= 0x20; return 0; }
        break;
    case 3:
        if (side_countRemainingMembers(a) >= 3) { *(unsigned short *)(o + 0x234) |= 0x20; return 0; }
        break;
    case 4:
        if (side_countRemainingMembers(a) >= 2) { *(unsigned short *)(o + 0x234) |= 0x20; return 0; }
        break;
    case 5:
        if (side_countRemainingMembers(a) >= 2) { *(unsigned short *)(o + 0x234) |= 0x20; return 0; }
        break;
    }
    *(unsigned short *)(o + 0x234) &= ~0x20;
    return 1;
}
