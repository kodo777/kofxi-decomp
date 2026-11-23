#include "symbols.h"

extern char g_3d4420[];
extern int g_3d4520;
extern int g_1dedddc0[];
extern void FUN_0034e010(void);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_0034b300 0x34B300, 80 bytes */
void FUN_0034b300(void)
{
    int p;

    p = (int)g_1dedddc0;
    FUN_00129f70(g_3d4420, p + 12);
    g_3d4520 = *(int *)(p + 0x4c);
    FUN_002099d0(FUN_0034e010);
}
