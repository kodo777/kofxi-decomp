#include "symbols.h"

extern int FUN_0020a360(unsigned short *s);
extern void FUN_0020da70(int, int, int, int, int, int);

/* FUN_0020dc30 0x20DC30, 192 bytes */
void FUN_0020dc30(int a0, int a1, int a2, unsigned short *p)
{
    unsigned short v;

    a0 -= FUN_0020a360(p);
    if (a0 < 0) {
        a0 = 0;
    }
    a1 += a0 << 5;
    for (v = *p; v != 0xffff; v = *p, a1 += 32) {
        if (v != 0xfffe) {
            FUN_0020da70(a1, a2, 128, 128, 128, v);
        }
        p++;
    }
}
