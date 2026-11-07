#include "symbols.h"

/* FUN_0016a310 0x16A310, 192 bytes */
int FUN_0016a310(int a0, int idx, unsigned short flags, int x)
{
    short t[32];
    short *src = (short *)&g_tbl_3630a0;
    short *dst = t;
    int i;
    unsigned short v;
    i = 16;
    do {
        i--;
        dst[0] = src[0];
        dst[1] = src[1];
        src += 2;
        dst += 2;
    } while (i > 0);
    if (idx == 0) {
        v = 0;
    } else if (idx == 1) {
        v = 0;
    } else if (idx < 18) {
        v = t[idx - 2];
    } else if (idx == 18) {
        v = 1;
    } else {
        v = t[idx - 3];
    }
    FUN_00173330(a0, (unsigned short)((flags & 0x3f00) | v), x);
    return 1;
}
