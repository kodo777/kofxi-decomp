#include "symbols.h"

typedef struct { char pad[0xc]; unsigned short flags; } S323980b;
typedef struct { char pad[0x10]; S323980b *p; } S323980a;
typedef struct { S323980a *a; char b; } S323980;
extern S323980 *director_getCtrlSlot(void);

/* director_killCtrlTask 0x323980, 96 bytes */
/* desc: Clears a control slot, flags its task for removal and kills the sprites belonging to it. */
void director_killCtrlTask(int a0, int a1)
{
    S323980 *p = director_getCtrlSlot();
    S323980a *q = p->a;
    p->a = 0;
    p->b = 0;
    if (q) {
        S323980b *r = q->p;
        r->flags |= 0x40;
        director_killCtrlSprites(a0, a1);
    }
}
