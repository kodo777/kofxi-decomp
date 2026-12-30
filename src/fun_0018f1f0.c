#include "symbols.h"

/* file_freeCharRes 0x18F1F0, 192 bytes */
/* desc: Frees the heap blocks of a character's resource, clears its record and marks its slot unused. */
void file_freeCharRes(unsigned short id)
{
    unsigned char *p = &g_9bbc40[id];
    unsigned char i = *p;
    if (i != 0xFF) {
        CharRes *r = &g_charRes[i];
        if (r->f14 != 0) {
            heap_freeAndClear(&r->f14);
        }
        if (r->f78 != 0) {
            heap_freeAndClear(&r->f78);
        }
        charRes_clear(r);
        *p = 0xFF;
        g_charSlot[id] = 0xFF;
    }
}
