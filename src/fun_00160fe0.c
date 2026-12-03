#include "symbols.h"

typedef struct {
    short x0;
    short x2;
    char pad4[0x38];
    short x3c;
    short x3e;
    char pad40[8];
    int x48;
    int x4c;
} S160fe0;

/* actor_setPosition 0x160FE0, 48 bytes */
/* desc: Sets an actor's x/y position, copies it to the first two halfwords and clears the words at 0x48 and 0x4c; battle scene
 * init uses it to place team members. */
void actor_setPosition(S160fe0 *p, short a, short b)
{
    p->x3c = a;
    p->x3e = b;
    p->x0 = p->x3c;
    p->x2 = p->x3e;
    p->x48 = 0;
    p->x4c = 0;
}
