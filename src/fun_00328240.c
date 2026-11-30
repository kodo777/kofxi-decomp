#include "symbols.h"

typedef struct S328240_in { char pad[0xc]; unsigned short flags; } S328240_in;
typedef struct S328240_e { char pad[0x10]; S328240_in *in; } S328240_e;
typedef struct S328240 {
    char pad0[0xd4]; unsigned short flags;
    char pad1[0x6]; short a;
    char pad2[0x6]; short b;
} S328240;

extern S328240_e **director_getCtrlSlot(int a, int b);

/* fun_00328240 0x328240, 112 bytes */
/* desc: If the sprite is in child-script mode, kills the child script's slot and returns 1. */
int director_spriteStopChild(void *arg)
{
    S328240 *p = (S328240 *)arg;
    S328240_e *e;
    if (p->flags & 0x400) {
        e = *director_getCtrlSlot(p->b, p->a);
        if (e != 0) {
            e->in->flags |= 0x20;
            director_killCtrlSprites(p->b, p->a);
        }
        return 1;
    }
    return 0;
}
