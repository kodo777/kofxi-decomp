/* NON-MATCHING best attempt: best 89.0%: callee-saved register assignment differs (target mask/a share s0, n=s6, i=s2, w=s3, b&0x200=s7, r=s8 with flag on stack; ours mask=s6, n=s0, i=s3, w=s2, r spilled). Tried: mask via temp/after switch, uchar params, volatile flag, swapped compare operand order */
#include "symbols.h"
extern unsigned short *FUN_0018de30(int a, int b);
extern int FUN_00171ab0(int a);
extern int FUN_00171b30(int a, int b);
extern int FUN_0018a0e0(int a);
extern char *FUN_0018a010(int a);

unsigned char FUN_0018e400(unsigned char a, int b, unsigned char c)
{
    volatile unsigned char flag;
    signed char list[5];
    unsigned short *p;
    unsigned short mask;
    unsigned char r = 0;
    int i, n;
    unsigned short w;
    unsigned char ok;

    mask = FUN_00171b30(FUN_00171ab0(b), 1) & 0xf00;
    switch (a & 0xff) {
    case 0:
        p = FUN_0018de30(c & 0xff, 7);
        flag = 0;
        break;
    case 1:
        p = FUN_0018de30(c & 0xff, 8);
        flag = 0;
        break;
    case 2:
        p = FUN_0018de30(c & 0xff, 9);
        flag = 1;
        break;
    case 3:
        p = FUN_0018de30(c & 0xff, 10);
        flag = 0;
        break;
    }
    if (p) {
        n = *p++;
        for (i = 0; i < n; i++) {
            w = *p++;
            ok = 0;
            if (!(w & 0x8000) || (b & 0x200)) {
                switch ((w >> 6) & 3) {
                case 0: ok = 1; break;
                case 1:
                    if ((FUN_0018a0e0(b) & 0xff) == (w & 0x3f)) ok = 1;
                    break;
                case 2:
                    if (*(unsigned short *)(FUN_0018a010(b) + 0xea) == (w & 0x3f)) ok = 1;
                    break;
                case 3: ok = 1; break;
                }
                if (ok) break;
            }
        }
        if (i >= n)
            return 0;
        if (!flag) mask = 0;
        if (mask) {
            for (i = 0; i < 4; i++) {
                int bit = 0x100 << i;
                if (mask & bit) {
                    r = i;
                    mask = mask & bit;
                }
            }
            if (!(w & mask))
                r = 0;
        } else {
            unsigned char cnt = 0;
            for (i = 0; i < 5; i++) {
                list[i] = -1;
                if (w & (0x100 << i))
                    list[cnt++] = i;
            }
            r = list[(unsigned char)(cnt * rand_unitFloat())];
        }
    }
    return r;
}
