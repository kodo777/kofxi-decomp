#include "symbols.h"

extern void FUN_003431d0(void);
extern void FUN_001a4810(int);
extern void task_setOrCreate(void *, int);
extern int FUN_00273a80(void);
extern void FUN_00273d78(void);
extern void FUN_002099d0(void *);
extern void FUN_00312360(void);
extern void FUN_003123a0(void);
extern void FUN_003126e0(void);
extern void FUN_00312740(void);
extern short g_1dfbe92;

/* FUN_00312630 0x312630, 176 bytes */
void FUN_00312630(void)
{
    FUN_003431d0();
    FUN_001a4810(g_1dfbe90);
    if (g_1dfbe90 != 0) {
        task_setOrCreate(FUN_003123a0, 1);
    } else {
        task_setOrCreate(FUN_00312360, 1);
    }
    if (FUN_00273a80() == -3) {
        FUN_00273d78();
        FUN_002099d0(FUN_003126e0);
        return;
    }
    g_1dfbe92 = 30;
    FUN_002099d0(FUN_00312740);
}
