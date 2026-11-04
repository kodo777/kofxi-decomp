#include "symbols.h"

extern char *FUN_0018a010(int p);
extern char *FUN_00189fe0(int p);
extern void FUN_00143850(void *a, int b);

/* FUN_001496e0 0x1496E0, 112 bytes */
int FUN_001496e0(unsigned short *a, char *b)
{
    int s = a[0];
    char *o;
    if (a[1] != 0) {
        o = FUN_0018a010(*(int *)(b + 220));
    } else {
        o = FUN_00189fe0(*(int *)(b + 220));
    }
    if (*(int *)(o + 1164) & 0x20000) {
        FUN_00143850(b, s);
    }
    return 2;
}
