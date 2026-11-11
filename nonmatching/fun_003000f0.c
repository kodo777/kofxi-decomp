/* NON-MATCHING best attempt: best 95.7%: only switch compare order differs (target tests -2,0,-1 with block layout -1,-2,default,0; CW emits compares in reverse source order and layout in source order, so plain switch cannot give both). Tried case reorders, if-chain not tried. Casts (void(*)(void))(int) on fe270 fn-ptr args fixed a1/a2 scheduling. */
#include "symbols.h"

extern void FUN_0011ee38(int, int, int *, int *, int);
extern void FUN_001284a8(char *, ...);
extern void FUN_00300270(void);
extern void FUN_002099d0(void (*)(void));
extern void FUN_002fda10(void);
extern char s_403150[];

/* FUN_003000f0 0x3000F0, 384 bytes */
void FUN_003000f0(void)
{
    int c;
    int b;
    int a;

    FUN_0011ee38(0, 0, &a, &b, 0);
    FUN_0011ed18(0, 0, &c);
    if (a != 2) {
        FUN_002fe270(0, 0, (void (*)(void))(int)FUN_003000f0);
        return;
    }
    switch (c) {
    case -1:
        FUN_002fe1b0(0x23, FUN_00300270, 0);
        return;
    case -2:
        FUN_002099d0(FUN_002fda10);
        return;
    default:
        FUN_002fe270(0, 0, (void (*)(void))(int)FUN_002fff90);
        return;
    case 0:
        FUN_001284a8(s_403150, s_4030e0);
        FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
        FUN_0011ed18(0, 0, &c);
        if (c > 0) {
            FUN_002fe1b0(0x13, FUN_00300270, 0);
        } else if (b < 0xE1) {
            FUN_002fe270(1, 0, (void (*)(void))(int)FUN_002fff90);
        } else {
            FUN_002099d0(FUN_002fda10);
        }
        return;
    }
}
