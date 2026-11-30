#include "symbols.h"

extern void side_getSlot1ActorById(int);

/* actor_getCmdMoveOverrideStub 0x165930, 32 bytes */
/* desc: Looks up the slot-1 actor but always returns 0, so the caller keeps the command slot's move value. */
int actor_getCmdMoveOverrideStub(int *a)
{
    side_getSlot1ActorById(a[55]);
    return 0;
}
