#include "symbols.h"

typedef struct { char pad[0x406]; unsigned short t[1]; } T1452d0;

/* bullet_cmdAddVar 0x1452D0, 48 bytes */
/* desc: Script command that adds to a script variable. */
int bullet_cmdAddVar(unsigned short *arg0, T1452d0 *arg1)
{
    arg1->t[arg0[0]] += arg0[1];
    return 2;
}
