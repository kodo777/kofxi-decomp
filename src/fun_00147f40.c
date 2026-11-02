#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);
extern int FUN_0018b570(char *p);

/* FUN_00147f40 0x147F40, 80 bytes */
int FUN_00147f40(unsigned short *a, char *b)
{
    unsigned short v = *a;
    if (FUN_0018b570(b)) {
        FUN_00143850(b, v);
    }
    return 1;
}
