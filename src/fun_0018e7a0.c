#include "symbols.h"

/* file_findFreeCharResSlot 0x18E7A0, 112 bytes */
/* desc: Returns the first resource index 0..31 not used by any of the 128 g_charSlot entries, or 255 if all are taken. */
int file_findFreeCharResSlot(void)
{
    int i;
    int j;
    int free;
    unsigned char *p;

    for (i = 0; i < 32; i = (i + 1) & 0xFF) {
        free = 1;
        p = g_charSlot;
        for (j = 0; j < 128; j++) {
            if (*p++ == (i & 0xFF)) {
                free = 0;
            }
        }
        if (free) {
            return i;
        }
    }
    return 255;
}
