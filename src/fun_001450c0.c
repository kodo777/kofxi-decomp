#include "symbols.h"

extern char *FUN_00142270(char *p);

/* FUN_001450c0 0x1450C0, 112 bytes */
int FUN_001450c0(unsigned short *a, char *b)
{
    char *p;
    if (*(unsigned *)(b + 220) & 0x1E03C00) {
        p = FUN_00142270(b);
        p[247] = *a;
        *(unsigned *)(p + 1176) |= 0x40;
    } else {
        b[247] = *a;
        *(unsigned *)(b + 1176) |= 0x40;
    }
    return 1;
}
