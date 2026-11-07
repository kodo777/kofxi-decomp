#include "symbols.h"

extern unsigned char g_9bdb53[];
extern char g_9bdb80[];
extern int side_isMemberFieldNonPositive(unsigned a);

/* FUN_0013edb0 0x13EDB0, 192 bytes */
int FUN_0013edb0(int a, char *p)
{
    if (a == 0) {
        if (side_isMemberFieldNonPositive(*(unsigned *)(p + 0xdc)) == 0) {
            *(unsigned short *)(p + 0x234) |= 0x80;
            return 0;
        }
    } else {
        int o = ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x248;
        short *t = (short *)(g_9bdb80 + o);
        if (t[g_9bdb53[o]] > 0) {
            *(unsigned short *)(p + 0x234) |= 0x80;
            return 0;
        }
    }
    *(unsigned short *)(p + 0x234) &= 0xff7f;
    return 1;
}
