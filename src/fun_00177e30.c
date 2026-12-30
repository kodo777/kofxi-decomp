#include "symbols.h"

extern int heap_arenaAlloc(void *, int);

#pragma push
#pragma opt_propagation off
/* desc: Allocates an entry's transfer buffer from its unpacked header if it does not have one. */
int result_allocVtransBuffer(unsigned short idx) {
    ResTexHdr *s;
    ResSlot *e;
    int n;
    int p;
    int sz = 12;

    if (g_9bacf0[idx] != 0) {
        return 0;
    }
    e = &g_9baf70[idx];
    if (e->list.textures == 0) {
        s = g_9ba580[idx];
        n = s->cols * s->rows;
        p = heap_arenaAlloc(&g_9bad78, (sz * n + 31) & ~31);
        if (p != 0) {
            e->list.textures = (NjTexName *)p;
            e->list.nbTexture = n;
            e->info = s->texBase;
            return 1;
        }
        return 0;
    }
    return e->info != 0;
}
#pragma pop
