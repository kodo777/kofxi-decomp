#include "symbols.h"

extern char *FUN_00189fe0(int p);
extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00149860 0x149860, 112 bytes */
int FUN_00149860(unsigned short *a, char *b)
{
    unsigned short x = a[0];
    unsigned short m = a[1];
    char *o = FUN_00189fe0(*(int *)(b + 220));
    if (*(unsigned short *)(o + 1156) & m) {
        FUN_00143850(b, x);
    }
    return 2;
}
