/* NON-MATCHING best attempt: best 20.5%: CW still keeps the loop rolled (19.7% this round). Tried 2026-11-26: #pragma opt_findoptimalunrollfactor off (+unroll_count 8, instr_count 100): no effect; header struct {int n; int off[1];} with base->off[start]: same code as base[start+1]; plain extern unsigned short g_1dcf010 instead of the *(unsigned short*)& cast: same code. Other unroll pragmas in b198: opt_addgotounrolledlooptest, opt_full_unroll_limit, opt_unrollpostloop (untried). Matched runtime x8 unroll for comparison: 0x18A2F0 (plain for, i=0, read-only body), so the blocker is probably the stores in the body or the runtime start; untried: hand-unrolled x8 with the target's trip test, other compiler builds */
/* NON-MATCHING best attempt: best 20.5%: prologue stores match, but CW never unrolls the copy loop x8 (with signed-overflow trip check) as the target does; tried for/while/do-while, index vs pointer, start param vs local i */
/* this attempt keeps its own declaration of g_1dcd810 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define g_1dcd810 g_1dcd810_symbols_h
/* symbols.h declares these with other types; this attempt keeps its own (scripts/nmref.sh: SAME) */
#define FUN_003221b0 FUN_003221b0_symbols_h
#define FUN_001014c8 FUN_001014c8_symbols_h
#define g_1dcf010 g_1dcf010_symbols_h
#include "symbols.h"
#undef FUN_003221b0
#undef FUN_001014c8
#undef g_1dcd810
#undef g_1dcf010

typedef struct { int p; int a; int pad; int b; int pad2; int c; } T_ent;
extern T_ent g_1dcd810[];
extern int g_1dcf040[];
extern char g_1dcf044[];
extern volatile unsigned short g_1dcf010;   /* volatile: the counter store stays after the entry stores (the entry at index 256 is the counter itself) */
#define CNT g_1dcf010

typedef struct { int n; int off[1]; } T_hdr;
/* FUN_003221b0 0x3221B0, 1072 bytes */
void FUN_003221b0(T_hdr *base, int start, int a2, int a3, int a4, int idx, int a6)
{
    int n;
    g_1dcf040[idx * 2] = (int)base;
    g_1dcf044[idx * 8] = 1;
    ((int *)g_1dcf028)[idx] = CNT;
    ((int *)g_1dcf018)[idx] = a6;
    n = base->n;
    if (n < start) start = n;
    for (; start < n; start++) {
        T_ent *e = &g_1dcd810[CNT];
        e->p = (int)base + (base->off[start] & 0xffffff);
        e->c = a4;
        e->a = a2;
        e->b = a3;
        CNT++;
    }
}
