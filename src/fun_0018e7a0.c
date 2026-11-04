#include "symbols.h"

/* FUN_0018e7a0 0x18E7A0, 112 bytes */
int FUN_0018e7a0(void)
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
