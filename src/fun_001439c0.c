#include "symbols.h"

extern int FUN_001422c0(unsigned short, unsigned short, unsigned short, short, short, char *);

/* FUN_001439c0 0x1439C0, 224 bytes */
int FUN_001439c0(unsigned short *a0, char *a1)
{
    if (*(unsigned char *)(a1 + 0x438) & 2) {
        short x = (float)(unsigned)a0[3] * *(float *)(a1 + 0x90);
        short y = (float)(unsigned)a0[4] * *(float *)(a1 + 0x94);
        FUN_001422c0(a0[0], a0[1], a0[2], x, y, a1);
    }
    return 5;
}
