/* NON-MATCHING best attempt: best 99.1%: size now exact (412). Fix: case -2 as if(a==2){if(g)fe270(32..);else{g=1;continue;}}else fe0d0(9,fec50); then shared g=1;return (93.4->99.1). Left: in 3 calls (a!=2 fe0d0(9,fec50), fe270(2,fee10,fec50), -2 else fe0d0(9)) target sets a1/a2 first and li a0 in jal delay slot; ours li a0 first, addiu a1 in delay. Default-case fe0d0(9) and fe270(32,x,0) already match. Tried: static inline wrappers taking the fn ptrs (no change), unprototyped cast call (jalr, worse). Untried: block-local fn-ptr temps, char/short first param type, arg as variable. */
#include "symbols.h"

extern void FUN_002fd4a0(void);
extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_002fee10(void);
extern void FUN_002fef50(void);
extern void FUN_002fec70(void);
extern unsigned char g_1cb0c20;

static inline void go9(void (*f)(void))
{
    FUN_002fe0d0(9, f);
}

static inline void go2(void (*f)(void), void (*g)(void))
{
    FUN_002fe270(2, f, g);
}

/* FUN_002fec50 0x2FEC50, 448 bytes */
void FUN_002fec50(void)
{
    FUN_002fe270(20, FUN_002fec70, 0);
}

void FUN_002fec70(void)
{
    int a;
    int b;
    int c;
    int i = 0;

    FUN_002fd4a0();
    while (1) {
        FUN_0011ee38(0, 0, &a, 0, &b);
        FUN_0011ed18(0, 0, &c);
        if (a != 2) {
            g_1cb0c20 = 1;
            go9(FUN_002fec50);
            return;
        } else {
            switch (c) {
            case -1:
                if (g_1cb0c20 != 0) {
                    FUN_002fe270(32, FUN_002fec70, 0);
                    return;
                } else {
                    g_1cb0c20 = 1;
            case 0:
                    if (b == 0) {
                        i++;
                        if (i >= 5) {
                            go2(FUN_002fee10, FUN_002fec50);
                            return;
                        }
                        continue;
                    }
                    FUN_002099d0(FUN_002fef50);
                    return;
                }
            case -2:
                if (a == 2) {
                    if (g_1cb0c20 != 0) {
                        FUN_002fe270(32, FUN_002fec70, 0);
                    } else {
                        g_1cb0c20 = 1;
                        continue;
                    }
                } else {
                    go9(FUN_002fec50);
                }
                g_1cb0c20 = 1;
                return;
            default:
                FUN_002fe0d0(9, FUN_002fec50);
                return;
            }
        }
    }
}
