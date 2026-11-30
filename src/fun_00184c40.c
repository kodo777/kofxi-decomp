#include "symbols.h"

typedef struct KO {
    char pad[0xdc];
    struct KO *link;
    char pad2[0x100 - 0xe0];
    struct { unsigned short h; unsigned short x[3]; } s[1];
} KO;

typedef struct KP {
    char pad[0x494];
    unsigned int flags;
} KP;

extern KP *side_getPointActor(struct KO *p);

/* actor_armFlagHandlerEnds 0x184C40, 128 bytes */
/* desc: Arms a flag handler's contact end conditions once the actor or the opponent point actor has bit 0 of 0x494 clear. */
void actor_armFlagHandlerEnds(KP *a, int i)
{
    KO *o = (KO *)a;
    if (!(a->flags & 1)) {
        o->s[i].h |= 8;
    }
    if (!(side_getPointActor(o->link)->flags & 1)) {
        o->s[i].h |= 0x20;
    }
}
