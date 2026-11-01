/* NON-MATCHING best attempt: best 65.6%: 8x unrolled push loop (24-byte entries at 0x1dcd810, counter g_1dcf010) unrolls, but ours spills 4 quads vs 2 (stack 272 vs 176) and g_1dcf010 is short (lh) vs target lhu/andi; tried u16 local counter (56.6%), explicit +1 (60.5%) */
#include "symbols.h"

typedef struct { int a; int b; short c; int d; short e; int f; } T_1dcd810;
extern T_1dcd810 g_1dcd810[256];
extern struct { int p; signed char f; } g_1dcf040[];

/* FUN_003225e0 0x3225E0, 1168 bytes */
void FUN_003225e0(unsigned int *base, int idx, int arg, int slot, int arg5)
{
    int i;
    int n;
    char *pa, *pb;
    g_1dcf040[slot].p = (int)base;
    if (idx == 0) {
        g_1dcf040[slot].f = 1;
    } else {
        g_1dcf040[slot].f = 0;
    }
    ((int *)g_1dcf028)[slot] = (unsigned short)g_1dcf010;
    ((int *)g_1dcf018)[slot] = arg5;
    n = base[0];
    pa = (char *)base + (base[idx + 1] & 0xffffff);
    pb = (char *)base + (base[idx + 2] & 0xffffff);
    for (i = idx + 2; i < n; i++) {
        T_1dcd810 *e = &g_1dcd810[(unsigned short)g_1dcf010];
        e->a = (int)base + (base[i + 1] & 0xffffff);
        e->b = arg;
        e->d = (int)pa + 2;
        e->f = (int)pb + 2;
        g_1dcf010++;
    }
}
