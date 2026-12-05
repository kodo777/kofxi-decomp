#include "symbols.h"

extern int side_getExtraTaskByIndex(unsigned a, unsigned char b);
extern int side_getMemberActor(int a);

/* actor_getOwnerActor 0x142270, 80 bytes */
/* desc: Returns the owning actor from the id bits, either an extra side task's work or the side member actor. */
int actor_getOwnerActor(Actor *obj)
{
    unsigned a = *(unsigned *)(((int)obj) + 220);
    if (a & 0x1e00000) {
        return *(int *)(side_getExtraTaskByIndex(a, obj->extraSlot) + 16);
    }
    return side_getMemberActor(a);
}
