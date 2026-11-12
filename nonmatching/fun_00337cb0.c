/* NON-MATCHING best attempt: best 99.4%: only a0/a1/a2 swap for st/k/const3 (target st=a0,k=a1; ours st=a2,k=a0). Tried switch case order 0/1,2,3, re-read p->214 for decrement, local decl order, register st */
#include "symbols.h"
extern int FUN_00171ab0(int a);
extern void FUN_0016a220(int a, int b, int c, int d);

/* FUN_00337cb0 0x337CB0, 448 bytes */
void FUN_00337cb0(int x, char *p)
{
    int s0 = FUN_00171ab0(*(int *)(p + 0xdc));
    int k;
    register int st;
    st = *(int *)(p + 0x214);
    k = x / 3;
    if (st == 1 && !(*(int *)(p + 0x490) & 0x2000)) {
        switch (k) {
        case 0:
        case 1:
            FUN_0016a220(s0, 0, 0, 1);
            FUN_0016a220(s0, 3, 0, 1);
            *(int *)(p + 0x238) = 0;
            *(int *)(p + 0x214) = 0;
            break;
        case 2:
            FUN_0016a220(s0, 0, 0, 1);
            FUN_0016a220(s0, 0x30, 0, 1);
            FUN_0016a220(s0, 3, 0, 1);
            *(int *)(p + 0x214) = 0;
            break;
        case 3:
            FUN_0016a220(s0, 0, 0, 1);
            FUN_0016a220(s0, 0x30, 0, 1);
            FUN_0016a220(s0, 3, 0, 1);
            *(int *)(p + 0x214) = 20;
            break;
        default:
            break;
        }
        *(short *)(p + 0x20c) = 6;
        *(int *)(p + 0x220) = 0;
        *(short *)(p + 0x22a) = *(short *)(p + 0x228);
        *(short *)(p + 0x228) = 0;
        return;
    }
    if (k == 3 && (st != 0 || (*(int *)(p + 0x490) & 0x2000))) {
        if (st > 0)
            *(int *)(p + 0x214) -= 1;
        FUN_0016a220(s0, 3, 0, 1);
    }
}
