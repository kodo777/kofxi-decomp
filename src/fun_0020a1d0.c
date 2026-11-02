#include "symbols.h"

extern void FUN_00225ef8(int);
extern void FUN_001a47c0(int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00209830(void);
extern void FUN_0021fc08(void);
extern void FUN_0020a220(void);

/* FUN_0020a1d0 0x20A1D0, 80 bytes */
void FUN_0020a1d0(void)
{
    FUN_00225ef8(0);
    FUN_001a47c0(0);
    task_setOrCreate(FUN_00209830, 1);
    FUN_0021fc08();
    FUN_002099d0(FUN_0020a220);
    FUN_0020a220();
}
