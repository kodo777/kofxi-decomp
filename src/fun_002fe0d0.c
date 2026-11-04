#include "symbols.h"

extern void FUN_001a4740(int a);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_002fda10(void);
extern void FUN_002fdb40(void);
extern void FUN_002fdca0(void);
extern void (*g_1dfbe80)(void);

/* FUN_002fe0d0 0x2FE0D0, 128 bytes */
void FUN_002fe0d0(int a, void (*cb)(void))
{
    FUN_001a4740(a & 0xffff);
    if (cb != 0) {
        g_1dfbe80 = cb;
    } else {
        g_1dfbe80 = FUN_002fda10;
    }
    if (g_gameMode == 15) {
        FUN_002099d0(FUN_002fdb40);
        return;
    }
    FUN_002099d0(FUN_002fdca0);
}
