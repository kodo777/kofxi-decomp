/* NON-MATCHING best attempt: best 87.1%: last call FUN_002fe3d0(25,0,fn) schedules 'move a1,zero' before jal with addiu a2 in the delay slot; target has addiu a2 before jal and move a1 in the delay slot. Tried int/void* /unprototyped/(u16,fn,fn) prototypes, temp var for callback; no change */
/* this attempt keeps its own declaration of FUN_00300eb0 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define FUN_00300eb0 FUN_00300eb0_symbols_h
#include "symbols.h"
#undef FUN_00300eb0

extern void task_setOrCreate(void *, int);
extern void FUN_003433f0(void);
extern void D_3441F0(void);
extern void FUN_002fe3d0(unsigned short, void (*)(void), void (*)(void));
extern void FUN_00300f30(void);

/* FUN_00300eb0 0x300EB0, 128 bytes */
void FUN_00300eb0(void)
{
    void (*cb)(void);
    FUN_00300f30();
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    gfx_setFadeColors(0, 0, 0);
    FUN_001a4610(2);
    task_setOrCreate(FUN_003433f0, 0);
    cb = D_3441F0;
    FUN_002fe3d0(25, 0, cb);
}
