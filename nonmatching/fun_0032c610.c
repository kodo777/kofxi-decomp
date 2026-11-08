/* NON-MATCHING best attempt: best 99.6%: only slt dest reg differs (target slt at, ours slt v0) at the two hi-vs-y compares; regs fixed by decl order v,cnt,i,y; tried short/int hi, casts, negated compares, int lo */
#include "symbols.h"

extern short *FUN_0018a040(int i);
extern int FUN_0032a850(char *obj, unsigned short v);

/* FUN_0032c610 0x32C610, 224 bytes */
int FUN_0032c610(unsigned short *a, char *b)
{
    unsigned short v;
    int cnt;
    int i;
    short y;
    cnt = 0;
    i = 0;
    v = a[0];
    y = a[1];
    do {
        short *p = FUN_0018a040(i);
        if (p) {
            short lo = p[0];
            int hi = p[5];
            if (lo < y && !((short)hi < y)) {
                cnt++;
            } else if (!(y < (short)hi) && y < lo) {
                cnt++;
            }
        }
        i++;
    } while (i < 4);
    if (cnt) FUN_0032a850(b, v);
    return 2;
}
