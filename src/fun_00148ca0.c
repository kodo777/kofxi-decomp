#include "symbols.h"

extern char *FUN_00142270(char *p);
extern int FUN_00143850(char *p, unsigned short v);

/* fun_00148ca0 0x148CA0, 112 bytes */
int FUN_00148ca0(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    unsigned short w = a[1];
    char *o = FUN_00142270(b);
    if ((*(int *)(o + 1176) & 0x20) && *(unsigned short *)(o + 236) == w) {
        FUN_00143850(b, v);
    }
    return 2;
}
