#include "symbols.h"

/* snd_resetSideCharaBanks 0x14B010, 32 bytes */
/* desc: Marks both per-side character sound bank ids as not loaded. */
void snd_resetSideCharaBanks(void)
{
    g_415d41 = 0xFF;
    g_415d40[0] = 0xFF;
}
