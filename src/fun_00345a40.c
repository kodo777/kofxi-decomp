#include "symbols.h"

extern int FUN_001a80e8(void);
extern void FUN_001a8108(int *);
extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern char D_343FF0[];
extern void FUN_003445c0(void);
extern void FUN_00344610(void);
extern void FUN_00344840(void);

/* FUN_00345a40 0x345A40, 160 bytes */
void FUN_00345a40(void)
{
    int v[196];

    if (FUN_001a80e8() == 0) {
        FUN_001a8108(v);
        if (v[0] < 0) {
            FUN_001a48c0(0x33);
            task_setOrCreate(D_343FF0, 1);
            FUN_00156350((int)FUN_003445c0, (SceneFn)FUN_00344840);
        } else {
            FUN_001a48c0(0x34);
            task_setOrCreate(D_343FF0, 1);
            FUN_00156350((int)FUN_00344610, (SceneFn)FUN_00344840);
        }
    }
}
