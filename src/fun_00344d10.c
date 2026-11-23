#include "symbols.h"

extern int g_1de42f8;
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00344ca0(void);
extern void FUN_00344d70(void);

/* FUN_00344d10 0x344D10, 96 bytes */
void FUN_00344d10(void)
{
    volatile unsigned short *t = (volatile unsigned short *)&g_1dfbe90;
    int v = *t + 1;
    if (v >= g_1de42f8) {
        FUN_002099d0(FUN_00344d70);
    } else {
        *t = v;
        FUN_002099d0(FUN_00344ca0);
        FUN_00344ca0();
    }
}
