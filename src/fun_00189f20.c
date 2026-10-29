#include "symbols.h"

extern int *g_9bdbc8[][146];

/* FUN_00189f20 0x189F20, 64 bytes */
int *FUN_00189f20(unsigned int a)
{
    return g_9bdbc8[(a & 0xc) >> 2][(a & 0x30) >> 4];
}
