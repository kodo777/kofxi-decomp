#include "symbols.h"

extern char *FUN_00189fe0(int p);
extern char *FUN_0018a010(int p);
extern int FUN_00143850(char *p, unsigned short v);

/* fun_00148dc0 0x148DC0, 112 bytes */
/* desc: Script command that jumps when the owner or linked actor has either of bits 0x6000 set at +0x48C. */
int bullet_cmdJumpIfFlags48cBits6000(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    char *o;
    if (a[1] != 0) {
        o = FUN_0018a010(*(int *)(b + 220));
    } else {
        o = FUN_00189fe0(*(int *)(b + 220));
    }
    if (*(int *)(o + 1164) & 0x6000) {
        FUN_00143850(b, v);
    }
    return 2;
}
