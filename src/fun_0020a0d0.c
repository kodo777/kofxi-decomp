#include "symbols.h"

/* FUN_0020a0d0 0x20A0D0, 80 bytes */
extern void FUN_001a48c0(int);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_002099e0(void *, int);
extern char D_344000[];
extern void FUN_0020a120(void);

void FUN_0020a0d0(void)
{
    g_1de4378 = 1;
    FUN_001a48c0(0x19);
    FUN_002099e0(D_344000, 1);
    FUN_002099d0(FUN_0020a120);
}
