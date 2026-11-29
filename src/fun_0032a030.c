#include "symbols.h"

typedef struct { char pad[8]; unsigned short f8; short fA; } S32a030;

/* desc: Stores an animation number and flags the animation state to reload it. */
int obj_animRequest(short a, S32a030 *p) {
    p->fA = a;
    p->f8 |= 8;
    return 0;
}
