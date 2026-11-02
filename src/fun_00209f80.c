#include "symbols.h"

extern int FUN_00343180(void);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00346930(void);
extern void FUN_00209fd0(void);

/* FUN_00209f80 0x209F80, 80 bytes */
void FUN_00209f80(void)
{
    if (FUN_00343180() != 0) {
        FUN_002099d0(FUN_00346930);
        return;
    }
    FUN_002099d0(FUN_00209fd0);
}
