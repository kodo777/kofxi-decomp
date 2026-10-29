#include "symbols.h"

extern int FUN_001b0348();
extern int FUN_001b1048();
extern void FUN_001b0a60();
extern void FUN_00101150();
extern int FUN_001b1328();
extern void FUN_001b04a0();
extern void FUN_001284a8();
extern void FUN_001b3fa8();
extern void FUN_001b40f0();
extern void FUN_001010b8();
extern char s_3dcdd0[];
extern int g_415d08;
extern int g_415d00;

/* FUN_0014adf0 0x14ADF0, 352 bytes */
unsigned long FUN_0014adf0(unsigned short a, int b)
{
    int h;
    int s;
    int st;

    h = FUN_001b0348(0, a);
    s = FUN_001b1048(h) << 11;
    FUN_001b0a60(h, s / 2048, b);
    FUN_00101150(0, 0);
    st = FUN_001b1328(h);
    while (st != 3) {
        if (st == 4) {
            FUN_001b04a0(h);
            FUN_001284a8(s_3dcdd0);
            h = FUN_001b0348(0, a);
            s = FUN_001b1048(h) << 11;
            FUN_001b0a60(h, s / 2048, b);
            FUN_00101150(0, 0);
        }
        FUN_001b3fa8();
        FUN_001b40f0();
        FUN_001010b8(0);
        st = FUN_001b1328(h);
    }
    FUN_001b04a0(h);
    g_415d08 = 0;
    g_415d00 = 0;
    return (unsigned int)s;
}
