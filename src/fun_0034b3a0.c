#include "symbols.h"
extern void FUN_00343460(void (*fn)(void));
extern char FUN_0034b350[];
extern char net_lobbyMenuLoop[];

/* FUN_0034b3a0 0x34B3A0, 64 bytes */
void FUN_0034b3a0(void)
{
    g_1de4378 = g_1dfbe90;
    task_setOrCreate((void (*)(void))FUN_0034b350, 1);
    FUN_00343460((void (*)(void))net_lobbyMenuLoop);
}
