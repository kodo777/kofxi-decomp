#include "symbols.h"

/* side_getMemberActor 0x189FE0, 48 bytes */
/* desc: Returns the actor work of the member selected by an actor id, or 0. */
int side_getMemberActor(int a)
{
    int *p = side_getMemberTask(a);
    if (p == 0) {
        return 0;
    }
    return p[4];
}
