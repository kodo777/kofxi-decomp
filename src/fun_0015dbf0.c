#include "symbols.h"

extern void FUN_00155940(void);
extern void FUN_0015e550(void);

/* FUN_0015dbf0 0x15DBF0, 64 bytes */
void FUN_0015dbf0(int *p)
{
    g_9bd9d0 = 0xFF;
    FUN_00155940();
    FUN_0015e550();
    FUN_00155dc0(p);
}
