/* NON-MATCHING best attempt: best 99.9%: fixed by (void (*)(void))(int)FUN_x casts on fe270 arg3 (83.6->95.4, a1/a2 order) and case order 'case 0: case -1:' before -2 body (95.4->99.9, test order -2,-1,0); goto loop in b==0 branch. Only diff: default 'b' targets the -2 else block (ours b 0x138, shared tail) instead of a separate default block at 0x5d0 with lui a2 hoisted into the b delay slot (target b 0x150). Next: try making default/else calls differ syntactically (else-less -2 with if(a!=2){fe270;return;} then 99d0), or default before case -2 in source */
#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*f)(void));
extern void FUN_002fda10(void);
extern void FUN_003005f0(void);
extern void FUN_00300450(void);
extern char g_1cb0c20;

/* FUN_00300490 0x300490, 352 bytes */
void FUN_00300490(void)
{
    int a, b, c;
    int i;

    i = 0;
loop:
    FUN_0011ee38(0, 0, &a, 0, &b);
    FUN_0011ed18(0, 0, &c);
    if (a != 0) {
        g_1cb0c20 = 1;
    }
    if (a != 2) {
        FUN_002fe270(0, 0, (void (*)(void))(int)FUN_00300450);
        return;
    }
    switch (c) {
    case 0:
    case -1:
        if (a != 2) {
            FUN_002fe270(0, 0, (void (*)(void))(int)FUN_00300490);
            return;
        }
        if (b == 0) {
            if (++i < 5) {
                goto loop;
            }
            FUN_002099d0(FUN_002fda10);
            return;
        }
        FUN_002099d0(FUN_003005f0);
        return;
    case -2:
        if (a == 2) {
            FUN_002099d0(FUN_002fda10);
        } else {
            FUN_002fe270(0, 0, (void (*)(void))(int)FUN_00300490);
        }
        return;
    default:
        FUN_002fe270(0, 0, (void (*)(void))(int)FUN_00300490);
        return;
    }
}
