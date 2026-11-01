#include "symbols.h"

extern int g_415d08;
extern void FUN_001b04a0(int a);

/* FUN_0014bd10 0x14BD10, 64 bytes */
void FUN_0014bd10(void)
{
    if (g_415d08 != 0) {
        FUN_001b04a0(g_415d08);
        g_415d08 = 0;
    }
}
