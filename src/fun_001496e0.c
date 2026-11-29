#include "symbols.h"

extern char *FUN_0018a010(int p);
extern char *FUN_00189fe0(int p);
extern void FUN_00143850(void *a, int b);

/* bullet_cmdJumpIfFlags48cBit20000 0x1496E0, 112 bytes */
/* desc: Script command that jumps when the owner or linked actor has bit 0x20000 set at +0x48C. */
int bullet_cmdJumpIfFlags48cBit20000(unsigned short *a, char *b)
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
