#include "symbols.h"

extern void debug_nameStub(void *p);
extern void result_freeHeapPtr(void *p);

/* result_freeResEntry 0x178090, 224 bytes */
/* desc: Frees all buffers of one resource index and clears its state flags. */
void result_freeResEntry(unsigned short id)
{
    int idx = id;
    ResSlot *p;
    unsigned char *f;

    if (idx < 128) {
        p = &g_9baf70[idx];
        if (p->list.textures != 0) {
            debug_nameStub(p);
            result_freeHeapPtr(&p->list.textures);
        }
        f = &g_9bac60[idx];
        *f &= 0xdf;
        if (p != 0) {
            p->info = 0;
        }
        result_freeHeapPtr(&g_9ba580[idx]);
        result_freeHeapPtr(&g_9ba380[idx]);
        *f = 0;
        g_9bad80[idx] = 0;
        g_9bacf0[idx] = 0;
    }
}
