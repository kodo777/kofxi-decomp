#include "symbols.h"

extern int FUN_00180190(void *a, void *b);
extern int FUN_001802a0(void *a, void *b);

/* FUN_00180640 0x180640, 128 bytes */
short FUN_00180640(char *a, char *b)
{
    short r = -1;
    int t = *(unsigned char *)(b + 12);
    if (t >= 27 && t < 32) {
        r = FUN_00180190(a, b);
    }
    if (!(*(int *)(a + 1328) & 0xc00)) {
        r = FUN_001802a0(a, b);
    }
    return r;
}
