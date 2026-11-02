#include "symbols.h"

extern int FUN_00142270(char *p);
extern int FUN_00143850(char *p, unsigned short v);

/* FUN_001453a0 0x1453a0, 96 bytes */
int FUN_001453a0(unsigned short *a, char *b)
{
    unsigned short t = a[0];
    if (*(unsigned *)(FUN_00142270(b) + 624) & 0x10) {
        FUN_00143850(b, t);
    }
    return 1;
}
