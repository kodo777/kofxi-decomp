#include "symbols.h"

/* FUN_00345ae0 0x345AE0, 64 bytes */
extern void FUN_001a48c0(int);
extern void FUN_002099e0(void *, int);
extern char D_343FF0[];
extern void FUN_003445c0(void);
extern void FUN_00344840(void);

void FUN_00345ae0(void)
{
    FUN_001a48c0(0x31);
    FUN_002099e0(D_343FF0, 1);
    FUN_00156350((int)FUN_003445c0, (SceneFn)FUN_00344840);
}
