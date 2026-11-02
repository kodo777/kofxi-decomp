#include "symbols.h"

extern void FUN_002099e0(void (*fn)(void), int a);
extern void FUN_00343460(void (*fn)(void));
extern char D_34B350[];
extern char D_34B420[];

/* FUN_0034b3a0 0x34B3A0, 64 bytes */
void FUN_0034b3a0(void)
{
    g_1de4378 = g_1dfbe90;
    FUN_002099e0((void (*)(void))D_34B350, 1);
    FUN_00343460((void (*)(void))D_34B420);
}
