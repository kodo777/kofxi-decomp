/* NON-MATCHING best attempt: best 20.5%: CW keeps the loop rolled; the target is CW's own runtime-count x8 unroll (n-i>=9 test, INT_MAX/sign-overflow checks, then while(i<n-8), remainder recomputes &base[i+1] from i). The body already matches the target: for(;start<n;start++){e=&g_1dcd810[CNT]; e->p=(int)base+(base[start+1]&0xffffff) (gives the dsll32/dsrl32 8); e->c=a4; e->a=a2; CNT++; e->b=a3;}. Tried here: index form base[start+1] in a plain for (19.7%), #pragma opt_unroll_count 8 + opt_unroll_instr_count 100 (no effect, 19.7%); opt_unroll_instr_count 200 is 'number is out of range'. Untried: other instr_count values (find the max), other compiler builds/flags for this file, a loop without the CNT global store (local counter written back) */
/* NON-MATCHING best attempt: best 20.5%: prologue stores match, but CW never unrolls the copy loop x8 (with signed-overflow trip check) as the target does; tried for/while/do-while, index vs pointer, start param vs local i */
/* this attempt keeps its own declaration of g_1dcd810 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define g_1dcd810 g_1dcd810_symbols_h
/* symbols.h declares these with other types; this attempt keeps its own (scripts/nmref.sh: SAME) */
#define FUN_003221b0 FUN_003221b0_symbols_h
#define FUN_001014c8 FUN_001014c8_symbols_h
#include "symbols.h"
#undef FUN_003221b0
#undef FUN_001014c8
#undef g_1dcd810

typedef struct { int p; int a; int pad; int b; int pad2; int c; } T_ent;
extern T_ent g_1dcd810[];
extern int g_1dcf040[];
extern char g_1dcf044[];
#define CNT (*(unsigned short *)&g_1dcf010)

#pragma opt_unroll_count 8
#pragma opt_unroll_instr_count 100
/* FUN_003221b0 0x3221B0, 1072 bytes */
void FUN_003221b0(int *base, int start, int a2, int a3, int a4, int idx, int a6)
{
    int n;
    g_1dcf040[idx * 2] = (int)base;
    g_1dcf044[idx * 8] = 1;
    ((int *)g_1dcf028)[idx] = CNT;
    ((int *)g_1dcf018)[idx] = a6;
    n = base[0];
    if (n < start) start = n;
    for (; start < n; start++) {
        T_ent *e = &g_1dcd810[CNT];
        e->p = (int)base + (base[start + 1] & 0xffffff);
        e->c = a4;
        e->a = a2;
        CNT++;
        e->b = a3;
    }
}
