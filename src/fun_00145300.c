#include "symbols.h"

typedef struct { char pad[0x406]; unsigned short v[1]; } T145300;

/* bullet_cmdSubVar 0x145300, 48 bytes */
/* desc: Script command that subtracts from a script variable. */
int bullet_cmdSubVar(unsigned short *a, T145300 *b)
{
    b->v[a[0]] -= a[1];
    return 2;
}
