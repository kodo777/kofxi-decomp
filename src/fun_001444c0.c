#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);
extern int FUN_001601a0(char *p);

/* FUN_001444c0 0x1444C0, 144 bytes */
int FUN_001444c0(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    unsigned short n = a[1];
    char *q;
    if (n != 0) {
        n = n - 1;
    }
    q = b + 0x268;
    if (FUN_001601a0(q) != 0 && n <= *(unsigned char *)(q + 0x13)) {
        FUN_00143850(b, v);
    }
    return 2;
}
