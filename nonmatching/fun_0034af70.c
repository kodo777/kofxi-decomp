/* NON-MATCHING best attempt: best 99.8%: (was 81.6%) fix was 2nd arg = reloaded g_3d4098 + (i%20)*34 + 2 (not +i) and i reused for rem*34. Only diff left: addu a1,a3,v1 (target i+base) vs ours v1,a3 at the p=base+i add before lbu 1(a1); tried p=i+base, p temp, Ent34[i].b[1] struct index, all same. Also renamed func_0034B030 -> FUN_0034b030 (linker needed it). Good permuter candidate (operand order only) */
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
    int q;
    int i = g_1dfbe96;
    q = (i + 20) / 20;
    i = i % 20;
    ((struct Ent34 *)g_3d4098)[i].b[1] |= q;
    if (q == 2)
        t = g_9bece0 + g_1dfbe94;
    else
        t = g_9bef90 + g_1dfbe94;
    FUN_00127120(t, ((struct Ent34 *)g_3d4098)[i].b + 2, 32);
}

void FUN_0034b030(void)
{
    if (FUN_001a3420(3, 0, 0) & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        task_setOrCreate(FUN_0034a2a0, 1);
        FUN_002099d0(FUN_0034abe0);
    }
}
