#include "symbols.h"

typedef struct { char pad[8]; unsigned short f8; short fA; } S32a030;

int FUN_0032a030(short a, S32a030 *p) {
    p->fA = a;
    p->f8 |= 8;
    return 0;
}
