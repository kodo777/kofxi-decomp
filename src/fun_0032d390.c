#include "symbols.h"

/* file_countFreeCharaCacheSlots 0x32D390, 64 bytes */
extern unsigned char g_9e9700[];

/* desc: Counts the empty entries of the three-entry character data cache. */
int file_countFreeCharaCacheSlots(void)
{
    int n = 0;
    int i;
    for (i = 0; i < 3; i++) {
        if (g_9e9700[i] == 0xFF) {
            n++;
        }
    }
    return n;
}
