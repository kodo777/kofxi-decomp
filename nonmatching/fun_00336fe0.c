/* NON-MATCHING best attempt: best 96.2%: early-return layout differs (target: 0x9bd590 test is beqz;nop;move v0,zero;b end;nop, o0 test is bnezl li 1; ours beqz+b with slot). Tried flat early returns, nested if(g_9e9738==0){...}, if/else nesting of g_9bd590 (94.9%); untried: switch(g_9bd590){case 0:..;default:return 0} */
#include "symbols.h"

extern void FUN_0013c3f0(char *o);
extern int FUN_0013e7f0(char *o, int a);
extern void FUN_00140740(int a, char *o);
extern unsigned char FUN_0018a9f0(char *o, int a);
extern void FUN_00337230(void);


/* FUN_00336fe0 0x336FE0, 592 bytes */
int FUN_00336fe0(char *o)
{
    if (g_gameMode != 8) return 1;
    if (g_9e9738 == 0) {
    if (g_9bd590) return 0;
    if (g_practice.o0) return 1;
    if (g_practice.o1 == 11) return 1;
    FUN_00337230();
    if (g_practice.o2 == 7) return 1;
    switch (g_practice.o4) {
    case 1:
        switch (g_practice.o1) {
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
            break;
        default:
            if (g_1d4d918 & 4) FUN_0013c3f0(o);
            break;
        }
        break;
    case 3:
        FUN_0013c3f0(o);
        break;
    case 5: case 6:
        if (!(*(int *)(o + 1172) & 0x400)) FUN_0013c3f0(o);
        break;
    case 2:
        if (g_1dde8d8 > 0) {
            g_1dde8d8 = g_1dde8d8 - 1;
            FUN_0013c3f0(o);
        }
        break;
    case 7:
        if (*(int *)(o + 1172) & 1) {
            if (g_9bda70 & 1) {
                if (FUN_0018a9f0(o, 0) != 255) {
                    if (FUN_0013e7f0(o, 0)) {
                        *(int *)(o + 532) = 1;
                        FUN_00140740(9, o);
                    }
                }
            } else {
                if (FUN_0018a9f0(o, 1) != 255) {
                    if (FUN_0013e7f0(o, 1)) {
                        *(int *)(o + 532) = 1;
                        FUN_00140740(10, o);
                    }
                }
            }
        }
        break;
    }
    }
    return 0;
}
