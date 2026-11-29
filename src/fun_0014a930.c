#include "symbols.h"

extern void FUN_0018b4f0(int);
extern void FUN_0018b5a0(int);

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
                FUN_0018b4f0(e);
                FUN_0018b5a0(e);
            }
            i++;
        } while (i < (unsigned int)g_9b6dc0);
    }
}
