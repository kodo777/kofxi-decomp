#include "symbols.h"

extern int FUN_001559f0(int a);
extern int FUN_00143850(char *p, unsigned short v);

/* fun_0032b5e0 0x32B5E0, 96 bytes */
int FUN_0032b5e0(unsigned short *a, char *b, int c)
{
    unsigned short v = *a;
    if (*(unsigned short *)(FUN_001559f0(c) + 0x12c) & 0x20) {
        FUN_00143850(b, v);
    }
    return 1;
}
