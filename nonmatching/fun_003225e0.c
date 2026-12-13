/* NON-MATCHING best attempt: best 76.3%: parked retry 2026-12-14: restored indexed base->e[i].off (76.3%; the saved q-pointer attempt was the 73.9% one). Tried: e=&g[cnt++] (70.7%, frame grows 0x10, worse); hoisting base+offB+2/base+offA+2 into body temporaries before e (copy-propagated away, identical 76.3%). Still differs: idx+2 scheduled early (ours t6 at word 29 vs target after g_1dcf018 addiu), n in $12 vs $8, preheader hoist order g_1dcd810 first (a5) vs target last (v1) after offB+2(a3)/offA+2(a1), so unrolled body is reallocated; addu operand order idx*4+a0 vs a0+idx*4 for p */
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
    for (i = idx + 2; i < n; i++) {
        T_1dcd810 *e = &g_1dcd810[*(unsigned short *)&g_1dcf010];
        e->a = (int)((char *)base + base->e[i].off);
        e->f = (int)((char *)base + offB + 2);
        e->b = arg;
        (*(unsigned short *)&g_1dcf010)++;
        e->d = (int)((char *)base + offA + 2);
    }
}
