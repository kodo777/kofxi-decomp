#include "symbols.h"

extern SceneFn g_fnTable_35e030[];

/* bullet_callScriptFunc 0x143880, 64 bytes */
/* desc: Calls the entry of the script function table selected by index on the object. */
int bullet_callScriptFunc(int a0, int idx)
{
    g_fnTable_35e030[idx](a0);
    return 1;
}
