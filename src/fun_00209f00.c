#include "symbols.h"

extern unsigned short g_1dfbe92;
extern void FUN_00209f40(void);
extern void FUN_002099d0(void (*fn)(void));

typedef struct { unsigned short timer; unsigned short b; } Tmr209f00;

/* FUN_00209f00 0x209F00, 64 bytes */
void FUN_00209f00(void)
{
    volatile Tmr209f00 *t = (volatile Tmr209f00 *)&g_1dfbe92;
    t->timer--;
    if (t->timer == 0) {
        FUN_002099d0(FUN_00209f40);
    }
}
