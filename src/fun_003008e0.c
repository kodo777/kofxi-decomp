#include "symbols.h"

extern void FUN_001a4740(int a);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_002fda30(void);
extern void FUN_002fda50(void);
extern void FUN_002fdb40(void);
extern void (*g_1dfbe80)(void);

/* FUN_003008e0 0x3008E0, 128 bytes */
void FUN_003008e0(int a, void (*cb)(void))
{
    FUN_001a4740(a & 0xffff);
    if (cb == 0) {
        g_1dfbe80 = FUN_002fda30;
    } else if ((int)cb == 1) {
        g_1dfbe80 = FUN_002fda50;
    } else {
        g_1dfbe80 = cb;
    }
    FUN_002099d0(FUN_002fdb40);
}
