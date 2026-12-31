#include "symbols.h"
#include "ee_hw.h"

extern void FUN_0010cee0();
extern void FUN_00102810();

typedef struct { float x, y, f; int pad; unsigned char t; } E31e;
typedef struct { E31e *list; float key; } A31e;

static inline int e31e_size(E31e *e)
{
    switch (e->t) {
    case 0:
        return 1;
    case 1:
    case 2:
        return 2;
    default:
        return 1;
    }
}

static inline int e31e_scrY(int y)
{
    return g_9cb280 != 0 ? (int)(y - 0x8000u) * 448 / 480 + 0x8000 : y;
}

/* fx_drawParticleLayerCallback 0x31E0F0, 1008 bytes */
#pragma push
/* desc: Draw-queue callback that draws those of an emitter's 100 particles whose key equals the entry's as small white squares. */
void fx_drawParticleLayerCallback(A31e *a)
{
    int i;
    int n = 0;
    E31e *e = a->list;
    float key = a->key;
    g_1dc0370 = (int *)g_700000d0;
    for (i = 0; i < 100; i++, e++) {
        if (e->f == key) {
            int x, y, v;
            int *q;
            v = e31e_size(e);
            x = (int)e->x;
            y = (int)e->y;
            if (v == 2) {
                x -= 1;
                y -= 1;
            }
            q = g_1dc0370;
            *(long long *)q = 0x40034000LL << 32 | 0x8001;
            *(long long *)(q + 2) = 0x5151;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = 255;
            g_1dc0370[1] = 255;
            g_1dc0370[2] = 255;
            g_1dc0370[3] = 128;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = x * 16 + 0x6c00;
            g_1dc0370[1] = e31e_scrY(y * 16 + 0x7100);
            g_1dc0370[2] = -22477;
            g_1dc0370[3] = 0;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = 255;
            g_1dc0370[1] = 255;
            g_1dc0370[2] = 255;
            g_1dc0370[3] = 128;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = (x + v) * 16 + 0x6c00;
            g_1dc0370[1] = e31e_scrY((y + v) * 16 + 0x7100);
            g_1dc0370[2] = -22477;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            n++;
            if (n >= 20) {
                g_700000c0 = 0;
                *(int *)&g_700000c0 = 20 * 5 + 0x10000000;
                g_70000710 = 0;
                *(int *)&g_70000710 = 0x70000000;
                FUN_0010cee0(0);
                FUN_00102810(g_9be688, &g_700000c0);
                while (EE_HW_R32(D2_CHCR) & 0x100) ;
                n = 0;
            }
        }
    }
    if (n != 0) {
        g_700000c0 = 0;
        *(int *)&g_700000c0 = n * 5 + 0x10000000;
        ((__int128 *)g_700000d0)[n * 5] = 0;
        *(int *)&((__int128 *)g_700000d0)[n * 5] = 0x70000000;
        FUN_0010cee0(0);
        FUN_00102810(g_9be688, &g_700000c0);
        while (EE_HW_R32(D2_CHCR) & 0x100) ;
    }
}
#pragma pop
