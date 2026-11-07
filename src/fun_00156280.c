#include "symbols.h"

extern int FUN_001a4da0(int a, int b);
extern void FUN_0019f580(int d, int s, int n);
extern void pool_freeBlockCoalesce(int key);

typedef struct { int p0, p4, p8, pC, p10, p14, p18, p1C; } G92;

/* FUN_00156280 0x156280, 192 bytes */
int FUN_00156280(int a, int b, int c, int d, int e)
{
    G92 *g = (G92 *)g_92f780;
    int v;
    if (c != 0) {
        v = FUN_001a4da0(1, (c + 31) & ~31);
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
