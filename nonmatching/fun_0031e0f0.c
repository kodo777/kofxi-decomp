/* NON-MATCHING best attempt: best 73.8%: frame 0x50 vs 0x40 (extra s2 saved), type test v1/a1 register choice differs, g_1dc0370 packet writes hoist reloads/lui differently (target reloads volatile ptr per store), 0x4003.. dli constant scheduling */
#include "symbols.h"

extern void FUN_0010cee0();
extern void FUN_00102810();

typedef struct { float x, y, f; int pad; unsigned char t; } E31e;
typedef struct { E31e *list; float key; } A31e;

/* FUN_0031e0f0 0x31E0F0, 1008 bytes */
void FUN_0031e0f0(A31e *a)
{
    int i;
    int n = 0;
    E31e *e = a->list;
    float key = a->key;
    g_1dc0370 = (int *)g_700000d0;
    for (i = 0; i < 100; i++, e++) {
        if (e->f == key) {
            int v = 1;
            int x, y, s;
            int *q;
            unsigned char t = e->t;
            if (t != 2 && (v = 1, t != 1)) {
                if (t != 0) {
                }
            } else {
                v = 2;
            }
            x = (int)e->x;
            y = (int)e->y;
            if (v == 2) {
                x -= 1;
                y -= 1;
            }
            *(long long *)g_1dc0370 = 0x40034000LL << 32 | 0x8001;
            *(long long *)(g_1dc0370 + 2) = 0x5151;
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
                *(__int128 *)0x700000c0 = 0;
                *(int *)0x700000c0 = 0x100000c0 | 0x64;
                *(__int128 *)0x70000710 = 0;
                *(int *)0x70000710 = 0x6fffa000;
                FUN_0010cee0(0);
                FUN_00102810(g_9be688, (void *)0x700000c0);
                while (g_1000a000 & 0x100) ;
                n = 0;
            }
        }
    }
    if (n != 0) {
        *(__int128 *)0x700000c0 = 0;
        *(int *)0x700000c0 = n * 5 + 0x10000000;
        ((__int128 *)0x700000d0)[n * 5] = 0;
        *(int *)&((__int128 *)0x700000d0)[n * 5] = 0x6fffe688;
        FUN_0010cee0(0);
        FUN_00102810(g_9be688, (void *)0x700000c0);
        while (g_1000a000 & 0x100) ;
    }
}
