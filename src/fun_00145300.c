#include "symbols.h"

typedef struct { char pad[0x406]; unsigned short v[1]; } T145300;

/* FUN_00145300 0x145300, 48 bytes */
int FUN_00145300(unsigned short *a, T145300 *b)
{
    b->v[a[0]] -= a[1];
    return 2;
}
