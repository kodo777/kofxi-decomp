#include "symbols.h"

extern T_1dcd810 *director_getSpriteSlot(int a, int b);

typedef struct { int a; int b; int c; short d; short e; short f; short g; } T_323ad0;

/* director_initSpriteState 0x323AD0, 112 bytes */
/* desc: Initialises the script state of a new director sprite task from its script entry. */
void director_initSpriteState(int a, int b, T_323ad0 *p, int c)
{
    T_1dcd810 *r = director_getSpriteSlot(a, c);
    p->d = 4;
    p->c = 0;
    p->f = b;
    p->g = a;
    p->a = r->f;
    p->b = 0;
    p->e = 0;
}
