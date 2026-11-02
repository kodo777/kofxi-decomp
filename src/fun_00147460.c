#include "symbols.h"

extern char *FUN_00189ec0(int v);
extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00147460 0x147460, 112 bytes */
int FUN_00147460(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    unsigned short m = a[1];
    char *p = FUN_00189ec0(*(int *)(b + 220));
    if (*(unsigned short *)(p + 30) & m) {
        FUN_00143850(b, v);
    }
    return 2;
}
