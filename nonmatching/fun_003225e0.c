/* NON-MATCHING best attempt: best 76.3% (was 65.6%), same size 1156: 24-bit bitfield {unsigned off:24; hi:8} for the header entries gives the target's dsll32/dsrl32 8 and the 2-quad spill (stack 176 now matches; the n-8 bound sits in s8 as in the target); separate g_1dcf044 {char f; pad[7]} array (not a g_1dcf040 struct member); u16 view (*(unsigned short*)&g_1dcf010) for lhu/andi; body order e->a, e->f, e->b, counter++, e->d matches the tail loop's store order. Left: register allocation (ours a4-a7/t regs in the unrolled body, target s1-s6), idx+2 computed early in ours, addu a3,v1,a0 operand order (tried &base->e[idx] and (E*)base+idx: same) */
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
