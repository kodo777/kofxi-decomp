/* NON-MATCHING best attempt: best 81.6%: g_3d4098 volatile gives two loads; register alloc differs (target keeps i in a3, t0 for q, lw scheduled after mult); reordering stmts gives 60.1%. func_0034B030 at 0x34b030 in same unit matches 100% */
#include "symbols.h"

extern void FUN_00127120(void *, void *, int);
extern unsigned short FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void *);
extern unsigned short g_1dfbe96;
extern unsigned short g_1dfbe94;
extern void FUN_0034a2a0(void);
extern void FUN_0034abe0(void);

/* FUN_0034af70 0x34AF70, 288 bytes */
void FUN_0034af70(void)
{
    struct Ent34 *t;
    unsigned char *p;
    int q;
    int i = g_1dfbe96;
    q = (i + 20) / 20;
    p = (unsigned char *)g_3d4098 + (i % 20) * 34;
    p[1] |= (unsigned char)q;
    if (q == 2)
        t = g_9bece0 + g_1dfbe94;
    else
        t = g_9bef90 + g_1dfbe94;
    FUN_00127120(t, g_3d4098 + i + 2, 32);
}

void func_0034B030(void)
{
    if (FUN_001a3420(3, 0, 0) & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        task_setOrCreate(FUN_0034a2a0, 1);
        FUN_002099d0(FUN_0034abe0);
    }
}
