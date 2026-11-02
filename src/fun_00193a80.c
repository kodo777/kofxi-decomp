#include "symbols.h"

extern void FUN_00155940(void);
extern void FUN_00193d10(void);
extern void FUN_00155dc0(int a);

/* FUN_00193a80 0x193A80, 64 bytes */
void FUN_00193a80(int a)
{
    g_9bd9d0 = 0xFF;
    FUN_00155940();
    FUN_00193d10();
    FUN_00155dc0(a);
}
