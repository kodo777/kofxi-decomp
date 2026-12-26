#include "symbols.h"

extern Actor *side_getPointActor(unsigned int side);
extern Actor *actor_getOwnerActor(Actor *a);
extern void obj_dispatchFlagHandlers(Actor *a, unsigned int flags);

/* FUN_00145130 0x145130, 192 bytes */
/* desc: Script opcode (3 words: flag word lo/hi, target): when script-control bit 1 is set, dispatches the flag handlers on the
 * actor itself (target 0) or its side's point actor (target 1), through the owner for a child object. */
int FUN_00145130(unsigned short *pc, Actor *a, Task *t)
{
    Actor *own;
    Actor *who;
    unsigned int flags;
    unsigned short target;

    flags = *pc++;
    flags |= *pc++ << 16;
    target = *pc++;
    if (a->scriptCtrlFlags & 2) {
        who = a;
        switch (target) {
        case 0:
            who = a;
            break;
        case 1:
            who = side_getPointActor(a->id);
            break;
        }
        if (a->id & 0x01E03C00) {
            own = actor_getOwnerActor(who);
            obj_dispatchFlagHandlers(own, flags);
        } else {
            obj_dispatchFlagHandlers(who, flags);
        }
    }
    return 3;
}
