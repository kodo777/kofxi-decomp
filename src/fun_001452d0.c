#include "symbols.h"

typedef struct { char pad[0x406]; unsigned short t[1]; } T1452d0;

/* FUN_001452d0 0x1452D0, 48 bytes */
int FUN_001452d0(unsigned short *arg0, T1452d0 *arg1)
{
    arg1->t[arg0[0]] += arg0[1];
    return 2;
}
