#include "symbols.h"

/* file_freeLoadSlots 0x18F5A0, 80 bytes */
/* desc: Frees all 32 loaded resource slots. */
void file_freeLoadSlots(void)
{
    int i;
    int *p = g_9bbb70;
    for (i = 0; i < 32; i++) {
        heap_freeAndClear(p);
        p++;
    }
}
