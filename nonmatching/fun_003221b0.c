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

typedef struct { unsigned int p; int a; int pad; int b; int pad2; int c; } T_ent;
extern T_ent g_1dcd810[];
extern int g_1dcf040[];
extern char g_1dcf044[];
#define CNT (*(unsigned short *)&g_1dcf010)

/* FUN_003221b0 0x3221B0, 1072 bytes */
void FUN_003221b0(int *base, int start, int a2, int a3, int a4, int idx, int a6)
{
    int n;
    int i;
    g_1dcf040[idx * 2] = (int)base;
    g_1dcf044[idx * 8] = 1;
    ((int *)g_1dcf028)[idx] = CNT;
    ((int *)g_1dcf018)[idx] = a6;
    n = base[0];
    i = start;
    if (n < i) i = n;
    if (i < n) {
        unsigned *q = (unsigned *)base + i + 1;
        do {
            T_ent *e = &g_1dcd810[CNT];
            e->p = (int)base + (*q & 0xffffff);
            e->c = a4;
            e->a = a2;
            CNT++;
            e->b = a3;
            q++;
            i++;
        } while (i < n);
    }
}
