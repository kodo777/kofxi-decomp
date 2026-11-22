/* NON-MATCHING best attempt: best 89.8%: unsigned short FUN_00171b30 / unsigned char FUN_0018a0e0 return types and non-volatile flag fix the 0xffff masks and move w&0x3f after the calls (89.0->89.8). Remaining: r (target s8) still spilled to stack with flag, frame 0xd0 vs 0xc0; a/c param regs swapped (target a->s0 shared with mask, c->s1); n/mask and i/w swapped. Declaration order, int vs uchar params, r init vs if(!p) r=0 make no difference (r=0 init with reordered decls 87.6%). Next: permuter, or a source shape that shortens r's live range */
#include "symbols.h"
extern unsigned short *FUN_0018de30(int a, int b);
extern int FUN_00171ab0(int a);
extern unsigned short FUN_00171b30(int a, int b);
extern unsigned char FUN_0018a0e0(int a);
extern char *FUN_0018a010(int a);

unsigned char FUN_0018e400(int a, int b, int c)
{
    unsigned short mask;
    unsigned char flag;
    signed char list[5];
    unsigned short *p;
    int n;
    unsigned char r = 0;
    unsigned short w;
    int i;
    unsigned char ok;

    mask = FUN_00171b30(FUN_00171ab0(b), 1) & 0xf00;
    switch (a & 0xff) {
    case 0:
        p = FUN_0018de30(c & 0xff,7);
        flag = 0;
        break;
    case 1:
        p = FUN_0018de30(c & 0xff,8);
        flag = 0;
        break;
    case 2:
        p = FUN_0018de30(c & 0xff,9);
        flag = 1;
        break;
    case 3:
        p = FUN_0018de30(c & 0xff,10);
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
                    if ((w & 0x3f) == FUN_0018a0e0(b)) ok = 1;
                    break;
                case 2:
                    if ((w & 0x3f) == *(unsigned short *)(FUN_0018a010(b) + 0xea)) ok = 1;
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
