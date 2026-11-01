#include "symbols.h"

extern void FUN_00155940(void);
extern void FUN_00155dc0(int a);
extern void FUN_00171790(void);

/* FUN_00170c70 0x170C70, 64 bytes */
void FUN_00170c70(int a)
{
    g_9bd9d0 = 0xFF;
    FUN_00155940();
    FUN_00171790();
    FUN_00155dc0(a);
}
