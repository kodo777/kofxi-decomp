#include "symbols.h"

extern void FUN_0014e3f0(int a, int b);

/* menu_stepIndexLeftRight 0x342B80, 144 bytes */
/* desc: Steps a wrapping index with left/right and plays the cursor sound when it changes. */
int menu_stepIndexLeftRight(int n, int cur, unsigned short flags)
{
    int c = cur & 0xff;
    int t;

    if (flags & 0x80) {
        if (c == 0) {
            t = (n & 0xff) - 1;
        } else {
            t = c - 1;
        }
        cur = t & 0xff;
    } else if (flags & 0x20) {
        if (c == (n & 0xff) - 1) {
            t = 0;
        } else {
            t = c + 1;
        }
        cur = t & 0xff;
    }
    if ((cur & 0xff) != (c & 0xff)) {
        FUN_0014e3f0(0x125, 0);
    }
    return cur;
}
