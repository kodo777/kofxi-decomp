#include "symbols.h"

extern int g_415d08;
extern void FUN_001b04a0(int a);

/* snd_cancelAfsRead 0x14BD10, 64 bytes */
/* desc: Closes the pending sound bank read handle if one is open. */
void snd_cancelAfsRead(void)
{
    if (g_415d08 != 0) {
        FUN_001b04a0(g_415d08);
        g_415d08 = 0;
    }
}
