#include "symbols.h"

extern void actor_updateTurnFlag(int);
extern void actor_turnAroundIfNeeded(int);

/* actor_updateListedFacing 0x14A930, 128 bytes */
/* desc: For each listed object with bit 0x40 at +0x438, updates its turn request and flips its facing if requested. */
void actor_updateListedFacing(void)
{
    unsigned int i;

    i = 0;
    if (g_9b6dc0 != 0) {
        do {
            int e = g_9b6bc0[i];
            if (*(unsigned char *)(e + 0x438) & 0x40) {
                actor_updateTurnFlag(e);
                actor_turnAroundIfNeeded(e);
            }
            i++;
        } while (i < (unsigned int)g_9b6dc0);
    }
}
