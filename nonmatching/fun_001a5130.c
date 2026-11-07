/* NON-MATCHING best attempt: best 78.2%: ours sinks &g_9eb8a4[i] address calc after the call (target holds it in s2 before jal, size in s0, a1 in s1); register-hinted locals give correct size 184 but 65.5%; tried struct/char-offset/pointer temps/register */
#include "symbols.h"

typedef struct { int v; int pad; } P9;
extern P9 g_9eb8a4[];

/* FUN_001a5130 0x1A5130 */
void FUN_001a5130(int *id, int a1, unsigned size)
{
    int i = 0;
    int *p;
    register P9 *u;
    register P9 *h;
    P9 *s = (P9 *)g_9eb8a0;

    if (size & 0x3f)
        size = (size + 0x40) & ~0x3f;
    for (; i < 10; i++, s++) {
        if (s->v == 0) {
            u = &((P9 *)g_9eb8a0)[i];
            h = &g_9eb8a4[i];
            u->v = 1;
            *id = i;
            p = pool_allocSlot9eb900();
            h->v = (int)p;
            p[0] = 0;
            p[1] = 0;
            p[2] = a1;
            p[3] = 1;
            p[4] = size;
            return;
        }
    }
}
