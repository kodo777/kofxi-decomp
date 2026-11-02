#include "symbols.h"

extern void FUN_00155940(void);
extern void FUN_00329fc0(void);
extern void FUN_00155dc0(int a);

/* FUN_00329920 0x329920, 64 bytes */
void FUN_00329920(int a)
{
    g_9bd9d0 = 0xFF;
    FUN_00155940();
    FUN_00329fc0();
    FUN_00155dc0(a);
}
