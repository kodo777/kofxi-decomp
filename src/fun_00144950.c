#include "symbols.h"

extern int FUN_00142270(char *p);
extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00144950 0x144950, 96 bytes */
int FUN_00144950(unsigned short *a, char *b)
{
    unsigned short t = a[0];
    if (*(unsigned *)(FUN_00142270(b) + 1176) & 0x20) {
        FUN_00143850(b, t);
    }
    return 1;
}
