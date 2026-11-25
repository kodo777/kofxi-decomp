/* NON-MATCHING best attempt: best 76.3%: parked retry 2026-11-26: optsweep #pragma opt_strength_reduction off on the saved attempt measured 71.7% by objdiff (fewer words differ but lower %); explicit header pointer q=&base->e[idx+2], q++ gives 73.9% with or without the pragma. Target walks the header with a pointer (t1=a0+i*4, lw 0x4(t1), t1+=0x20 unrolled; s0+=4 in tail) and loads &g_1dcd810 into v1 inside the preheader after t1; ours puts g_1dcd810 in a1/a5 and offA+2/offB+2 in a3/a4 vs target a1/a3. Left: unrolled-body register allocation, preheader order */
/* this unit keeps its own declaration of T_1dcd810, g_1dcd810 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define T_1dcd810 T_1dcd810_symbols_h
#define g_1dcd810 g_1dcd810_symbols_h
#include "symbols.h"
#undef T_1dcd810
#undef g_1dcd810

typedef struct { int a; int b; short c; int d; short e; int f; } T_1dcd810;
extern T_1dcd810 g_1dcd810[256];
extern struct { int p; int q; } g_1dcf040[];
extern struct { signed char f; char pad[7]; } g_1dcf044[];

typedef struct { unsigned off : 24; unsigned hi : 8; } E_3225e0;
typedef struct { int n; E_3225e0 e[1]; } H_3225e0;

/* FUN_003225e0 0x3225E0, 1168 bytes */
void FUN_003225e0(H_3225e0 *base, int idx, int arg, int slot, int arg5)
{
    int i;
    int n;
    unsigned int offA, offB;
    E_3225e0 *p;
    E_3225e0 *q;
    g_1dcf040[slot].p = (int)base;
    if (idx == 0) {
        g_1dcf044[slot].f = 1;
    } else {
        g_1dcf044[slot].f = 0;
    }
    ((int *)g_1dcf028)[slot] = (*(unsigned short *)&g_1dcf010);
    ((int *)g_1dcf018)[slot] = arg5;
    p = (E_3225e0 *)base + idx;
    n = base->n;
    offA = p[1].off;
    offB = p[2].off;
    q = &base->e[idx + 2];
    for (i = idx + 2; i < n; i++, q++) {
        T_1dcd810 *e = &g_1dcd810[*(unsigned short *)&g_1dcf010];
        e->a = (int)((char *)base + q->off);
        e->f = (int)((char *)base + offB + 2);
        e->b = arg;
        (*(unsigned short *)&g_1dcf010)++;
        e->d = (int)((char *)base + offA + 2);
    }
}
