#include "symbols.h"

typedef struct { char pad0[0x124]; char f124[0x150]; unsigned char f274; char pad275[0x47]; unsigned char f2BC; } S32ac30;

extern void FUN_0032a030(unsigned short a, void *p);

int FUN_0032ac30(unsigned short *a, S32ac30 *p)
{
    if (p->f274 & 2) {
        FUN_0032a030(*a, p->f124);
    }
    p->f2BC = 1;
    return 1;
}
