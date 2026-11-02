#include "symbols.h"

extern void FUN_002099e0(void *, int);
extern void FUN_00343460(void (*fn)(void));
extern void FUN_003491b0(void);
extern void FUN_00349280(void);

/* FUN_00349200 0x349200, 64 bytes */
void FUN_00349200(void)
{
    g_1de4378 = 0;
    FUN_002099e0(FUN_003491b0, 1);
    FUN_00343460(FUN_00349280);
}
