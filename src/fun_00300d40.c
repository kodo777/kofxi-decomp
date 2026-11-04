#include "symbols.h"

extern char s_4031a0[];
extern void FUN_003008e0(int a, void (*cb)(void));
extern void FUN_00300960(unsigned short a, void (*cb)(void));
extern void FUN_002fda70(void);
extern void FUN_00300de0(void);

/* FUN_00300d40 0x300D40, 160 bytes */
void FUN_00300d40(void)
{
    int v;

    FUN_0011f028(0, 0, s_4031a0, 0, -1, 0);
    FUN_0011ed18(0, 0, &v);
    if (v < -10) {
        FUN_003008e0(17, FUN_002fda70);
        return;
    }
    if (v <= 0) {
        FUN_003008e0(24, FUN_002fda70);
        return;
    }
    FUN_00300960(38, FUN_00300de0);
}
