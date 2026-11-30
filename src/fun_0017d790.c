#include "symbols.h"

/* side_initDirectorWork 0x17d790, 160 bytes */
/* desc: Initialises a side director's work area, marking the current member and clearing the posted state requests. */
void side_initDirectorWork(unsigned char *arg0, int arg1)
{
    int i;
    unsigned char *e;

    arg0[0] = arg1;
    for (i = 0; i < 3; i++) {
        e = arg0 + i;
        e[1] = 0;
        if (i == g_sides[arg1].b28) {
            e[4] = 1;
        } else {
            e[4] = 5;
        }
        e[7] = 0;
        e[10] = 0xFF;
        e[13] = 0xFF;
        e[16] = 0xFF;
    }
    arg0[0x13] = 0;
    *(short *)(arg0 + 0x14) = 0;
    arg0[0x16] = 0;
    *(short *)(arg0 + 0x18) = 0;
    *(short *)(arg0 + 0x1a) = 0;
    *(short *)(arg0 + 0x1c) = 0;
}
