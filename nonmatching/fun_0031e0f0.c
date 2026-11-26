/* NON-MATCHING best attempt: best 81.5%: same length (1000 bytes) and frame 0x40 now. Levers that worked: #pragma push/opt_rebuildconditionals off/pop; switch(e->t){case 2: case 1: v=2; case 0: v=1; default: v=1;}; q=g_1dc0370 local for both 64-bit header sd stores (target loads the volatile pointer once); constants were wrong in the earlier attempt (0x70000710 and the tail quad get 0x70000000, 0x700000c0 gets 0x10000064; use g_700000c0, g_700000d0 symbols, raw *(volatile int*)0x1000a000). Still differs: the switch emits an extra beqz for case 0 and v=2 is not in the b delay slot, mfc1 x/y in a0/v1 vs a1/a0, the g_9cb280 if/else is laid out else-first in the target (beqzl, then branch, divide path falls through), 0x8001 constant scheduling. Next: try if (t==2||t==1) v=2; else if (t==0) {} with v=1 initialised, and a ternary / inverted if for g_9cb280 */
#include "symbols.h"

extern void FUN_0010cee0();
extern void FUN_00102810();

typedef struct { float x, y, f; int pad; unsigned char t; } E31e;
typedef struct { E31e *list; float key; } A31e;

/* FUN_0031e0f0 0x31E0F0, 1008 bytes */
#pragma push
#pragma opt_rebuildconditionals off
void FUN_0031e0f0(A31e *a)
{
    int i;
    int n = 0;
    E31e *e = a->list;
    float key = a->key;
    g_1dc0370 = (int *)g_700000d0;
    for (i = 0; i < 100; i++, e++) {
        if (e->f == key) {
            int v;
            int x, y, s;
            int *q;
            switch (e->t) {
            case 2:
            case 1:
                v = 2;
                break;
            case 0:
                v = 1;
                break;
            default:
                v = 1;
                break;
            }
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
            if (g_9cb280 == 0)
                s = y * 16 + 0x7100;
            else
                s = ((y * 16 + 0x7100 - 0x8000) * 448) / 480 + 0x8000;
            g_1dc0370[1] = s;
            g_1dc0370[2] = -22477;
            g_1dc0370[3] = 0;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = 255;
            g_1dc0370[1] = 255;
            g_1dc0370[2] = 255;
            g_1dc0370[3] = 128;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = (x + v) * 16 + 0x6c00;
            if (g_9cb280 == 0)
                s = (y + v) * 16 + 0x7100;
            else
                s = (((y + v) * 16 + 0x7100 - 0x8000) * 448) / 480 + 0x8000;
            n++;
            g_1dc0370[1] = s;
            g_1dc0370[2] = -22477;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            if (n >= 20) {
                g_700000c0 = 0;
                *(int *)&g_700000c0 = 0x10000000 | 0x64;
                *(__int128 *)0x70000710 = 0;
                *(int *)0x70000710 = 0x70000000;
                FUN_0010cee0(0);
                FUN_00102810(g_9be688, &g_700000c0);
                while (*(volatile int *)0x1000a000 & 0x100) ;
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
        while (*(volatile int *)0x1000a000 & 0x100) ;
    }
}
#pragma pop
