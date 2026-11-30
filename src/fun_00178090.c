#include "symbols.h"

extern unsigned char g_9bac60[];
extern char g_9bacf0[];
extern char g_9bad80[];
extern int g_9ba380[];
extern int g_9baf70[][3];
extern void debug_nameStub(int *p);
extern void FUN_001769b0(void *p);

/* FUN_00178090 0x178090, 224 bytes */
void FUN_00178090(unsigned short id)
{
    int idx = id;
    int *p;
    unsigned char *f;

    if (idx < 128) {
        p = g_9baf70[idx];
        if (p[0] != 0) {
            debug_nameStub(p);
            FUN_001769b0(p);
        }
        f = &g_9bac60[idx];
        *f &= 0xdf;
        if (p != 0) {
            p[2] = 0;
        }
        FUN_001769b0(&g_9ba580[idx]);
        FUN_001769b0(&g_9ba380[idx]);
        *f = 0;
        g_9bad80[idx] = 0;
        g_9bacf0[idx] = 0;
    }
}
