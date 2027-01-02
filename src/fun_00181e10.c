#include "symbols.h"

/* actor_branchCondLinkLanded 0x181E10, 96 bytes */
typedef struct Sub181 {
    char pad0[0x1C];
    int f1C;
    char pad20[0x490 - 0x20];
    unsigned int f490;
} Sub181;

typedef struct Obj181 {
    char pad0[0x51C];
    Sub181 *sub;
    char pad520[0x530 - 0x520];
    unsigned int flags;
} Obj181;

/* desc: Marks the link flag and succeeds when the linked actor is falling and no longer airborne, or does not exist. */
int actor_branchCondLinkLanded(Obj181 *o)
{
    Sub181 *s;
    unsigned short a = 0;
    o->flags |= 0x20000;
    s = o->sub;
    if (s == 0) {
        return 1;
    }
    if (s->f1C < 0) {
        a = 1;
    }
    if (a && !(s->f490 & 0x2000)) {
        return 1;
    }
    return 0;
}
