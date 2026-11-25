#include "symbols.h"

#pragma push
#pragma opt_propagation off

/* FUN_00357f00 0x357F00, 48 bytes */
void FUN_00357f00(void)
{
    unsigned short m = 0x3FFF;
    unsigned short v = m ^ g_9bec80;
    g_9e9718 |= v & 0x3FFF;
}

#pragma pop
