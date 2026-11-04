/* NON-MATCHING best attempt: best 82.3%: only branch polarity differs (target bnezl/bnel put the c-1 / c+1 arm in the delay slot, ours inverted); untried: swap ternary arms (c==0 ? n-1 : c-1; c==n-1 ? 0 : c+1) */
#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* FUN_00342af0 0x342AF0, 144 bytes */
int FUN_00342af0(int n, int cur, unsigned short flags)
{
    int c = cur & 0xff;
    int v;
    if (flags & 0x10) {
        v = c ? c - 1 : (n & 0xff) - 1;
        cur = v & 0xff;
    } else if (flags & 0x40) {
        v = (c != (n & 0xff) - 1) ? c + 1 : 0;
        cur = v & 0xff;
    }
    if ((cur & 0xff) != (c & 0xff)) {
        FUN_0014e3f0(0x125, 0);
    }
    return cur;
}
