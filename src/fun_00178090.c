#include "symbols.h"

extern unsigned char g_9bac60[];
extern char g_9bacf0[];
extern char g_9bad80[];
extern int g_9ba380[];
extern int g_9baf70[][3];
extern void debug_nameStub(int *p);
extern void result_freeHeapPtr(void *p);

/* result_freeResEntry 0x178090, 224 bytes */
/* desc: Frees all buffers of one resource index and clears its state flags. */
void result_freeResEntry(unsigned short id)
{
    int idx = id;
    int *p;
    unsigned char *f;

    if (idx < 128) {
        p = g_9baf70[idx];
        if (p[0] != 0) {
            debug_nameStub(p);
            result_freeHeapPtr(p);
        }
        f = &g_9bac60[idx];
        *f &= 0xdf;
        if (p != 0) {
            p[2] = 0;
        }
        result_freeHeapPtr(&g_9ba580[idx]);
        result_freeHeapPtr(&g_9ba380[idx]);
        *f = 0;
        g_9bad80[idx] = 0;
        g_9bacf0[idx] = 0;
    }
}
