/* NON-MATCHING best attempt: best 43.8% (plain (0x3FFF^g_9bec80)&0x3FFF). CW folds const into xori; target keeps 0x3fff in reg (daddiu a2) with xor, andi 0xffff, andi 0x3fff. Tried casts, local short/int mask var: all fold to xori. */
#include "symbols.h"

/* FUN_00357f00 0x357F00, 48 bytes */
void FUN_00357f00(void)
{
    int m = 0x3FFF;
    unsigned short v = m ^ g_9bec80;
    g_9e9718 |= v & m;
}
