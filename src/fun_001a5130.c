#include "symbols.h"

typedef struct { int *head; int pad; } Head9;
typedef struct { int used; int pad; } Used9;
extern Head9 g_9eb8a4[];

#pragma push
#pragma opt_propagation off
/* FUN_001a5130 0x1A5130 */
void FUN_001a5130(int *id, int a1, unsigned size)
{
    int i = 0;
    int *p;
    Used9 *u;

    if (size & 0x3f)
        size = (size + 0x40) & ~0x3f;
    u = (Used9 *)g_9eb8a0;
    do {
        if (u->used == 0) {
            int **h;
            ((Used9 *)g_9eb8a0)[i].used = 1;
            h = &g_9eb8a4[i].head;
            *id = i;
            p = *h = pool_allocSlot9eb900();
            p[0] = 0;
            p[1] = 0;
            p[2] = a1;
            p[3] = 1;
            p[4] = size;
            return;
        }
        i++;
        u++;
    } while (i < 10);
}
#pragma pop
