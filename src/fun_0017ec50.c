#include "symbols.h"

extern void actor_clearBranchCallbacks(Actor *p);
extern void actor_resetContactState(unsigned char *p);

/* actor_resetBranchContactState 0x17EC50, 64 bytes */
/* desc: Clears the branch callback lists, the contact state and the top two bits of byte 0x8C on state entry. */
void actor_resetBranchContactState(unsigned char *p)
{
    actor_clearBranchCallbacks((Actor *)p);
    actor_resetContactState(p);
    p[0x8c] &= 0x3f;
}
