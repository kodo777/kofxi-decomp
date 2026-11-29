#include "symbols.h"

/* com_checkMemberValueCond 0x13EDB0, 192 bytes */
/* desc: Script condition that tests whether a side or current-member value is positive. */
int com_checkMemberValueCond(int a, char *p)
{
    if (a == 0) {
        if (side_isMemberFieldNonPositive(*(unsigned *)(p + 0xdc)) == 0) {
            *(unsigned short *)(p + 0x234) |= 0x80;
            return 0;
        }
    } else {
        int o = ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x248;
        short *t = (short *)((char *)g_sides[0].h30 + o);
        if (t[*(unsigned char *)((char *)&g_sides[0].b03 + o)] > 0) {
            *(unsigned short *)(p + 0x234) |= 0x80;
            return 0;
        }
    }
    *(unsigned short *)(p + 0x234) &= 0xff7f;
    return 1;
}
