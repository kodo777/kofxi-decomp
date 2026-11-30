#include "symbols.h"
extern void FUN_0019f580(int d, int s, int n);
extern void pool_freeBlockCoalesce(int key);

typedef struct { int p0, p4, p8, pC, p10, p14, p18, p1C; } G92;

/* scene_setInitial 0x156280, 192 bytes */
/* desc: Sets the scene context's current scene function and argument and allocates and fills its work buffer. */
int scene_setInitial(int a, int b, int c, int d, int e)
{
    G92 *g = (G92 *)g_92f780;
    int v;
    if (c != 0) {
        v = heap_allocArray(1, (c + 31) & ~31);
        if (v == 0) {
            pool_freeBlockCoalesce((int)g);
            return 0;
        }
    } else {
        v = 0;
    }
    g->p8 = a;
    g->p1C = e;
    g->p10 = v;
    g->pC = 0;
    if (d != 0 && v != 0) {
        FUN_0019f580(v, d, c);
    }
    return 1;
}
