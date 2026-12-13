#include "symbols.h"

typedef struct { char pad[0xc]; unsigned short flags; } S323980b;
typedef struct { Task *a; char b; } S323980;
extern S323980 *director_getCtrlSlot(int a, int b);

/* director_killCtrlTask 0x323980, 96 bytes */
/* desc: Clears a control slot, flags its task for removal and kills the sprites belonging to it. */
void director_killCtrlTask(int a0, int a1)
{
    S323980 *p = director_getCtrlSlot(a0, a1);
    Task *q = p->a;
    p->a = 0;
    p->b = 0;
    if (q) {
        S323980b *r = ((S323980b *)q->work);
        r->flags |= 0x40;
        director_killCtrlSprites(a0, a1);
    }
}
