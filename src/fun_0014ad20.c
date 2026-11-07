#include "symbols.h"

extern int FUN_001b1328();
extern int FUN_001b12c0();
extern void FUN_001284a8(char *, ...);
extern void FUN_0014acb0(unsigned short, int);
extern int g_415d08;
extern int g_415d00;
extern char s_3dcdd0[];
extern char s_3dcdf0[];

/* FUN_0014ad20 0x14AD20, 208 bytes */
int FUN_0014ad20(unsigned short a, int b)
{
    int r = FUN_001b1328(g_415d08);

    if (r != 3) {
        if (r == 4) {
            FUN_001b04a0(g_415d08);
            g_415d08 = 0;
            FUN_001284a8(s_3dcdd0);
            FUN_0014acb0(a, b);
            return 0;
        }
        FUN_001284a8(s_3dcdf0);
        return 0;
    }
    g_415d00 = FUN_001b12c0(g_415d08);
    FUN_001b04a0(g_415d08);
    g_415d08 = 0;
    return 1;
}
