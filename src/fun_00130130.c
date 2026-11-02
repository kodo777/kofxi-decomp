#include "symbols.h"

extern void FUN_00155940(void);
extern void FUN_00130770(void);
extern void FUN_001548d0(void);
extern void FUN_00155dc0(int a);

/* FUN_00130130 0x130130, 80 bytes */
void FUN_00130130(int a)
{
    g_9bd9d0 = 0xFF;
    FUN_00155940();
    FUN_00130770();
    FUN_001548d0();
    FUN_00155dc0(a);
}
