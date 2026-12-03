#include "symbols.h"
#include "slot.h"


/* snd_checkSeSlotFree 0x14CEF0, 64 bytes */
/* desc: Returns the given slot index if that slot is free, else 0xff. */
int snd_checkSeSlotFree(int a)
{
    if (g_slots[a & 0xff].f0 == 0) {
        return a;
    }
    a = 0xff;
    return a;
}
