#include "symbols.h"

extern int FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int FUN_00343180(void);
extern void FUN_001a4810(int);
extern void FUN_002099d0(void *);
extern void task_setOrCreate(void *, int);
extern void func_00312370(void);
extern void FUN_00312820(void);
extern void FUN_00346930(void);

/* FUN_00312790 0x312790, 144 bytes */
void FUN_00312790(void)
{
    if (FUN_001a3420(3, 0, 0x2000) != 0) {
        FUN_0014e3f0(0x126, 0);
        if (FUN_00343180() != 0) {
            FUN_002099d0(FUN_00346930);
        } else {
            FUN_001a4810(2);
            g_1de4378 = 1;
            task_setOrCreate(func_00312370, 1);
            FUN_002099d0(FUN_00312820);
        }
    }
}
