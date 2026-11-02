#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00312790(void);
extern volatile unsigned short g_1dfbe92;

/* FUN_00312740 0x312740, 80 bytes */
void FUN_00312740(void)
{
    g_1dfbe92 = g_1dfbe92 - 1;
    if (g_1dfbe92 == 0) {
        FUN_002099d0(FUN_00312790);
    }
}
