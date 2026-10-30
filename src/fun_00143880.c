#include "symbols.h"

extern SceneFn g_fnTable_35e030[];

/* FUN_00143880 0x143880, 64 bytes */
int FUN_00143880(int a0, int idx)
{
    g_fnTable_35e030[idx](a0);
    return 1;
}
