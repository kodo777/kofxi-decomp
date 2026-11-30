#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* menu_stepIndexUpDown 0x342AF0, 144 bytes */
/* desc: Steps a wrapping index with up/down and plays the cursor sound when it changes. */
int menu_stepIndexUpDown(int n, int cur, unsigned short flags)
{
    int c = cur & 0xff;
    int v;
    if (flags & 0x10) {
        v = (c == 0) ? (n & 0xff) - 1 : c - 1;
        cur = v & 0xff;
    } else if (flags & 0x40) {
        v = (c == (n & 0xff) - 1) ? 0 : c + 1;
        cur = v & 0xff;
    }
    if ((cur & 0xff) != (c & 0xff)) {
        FUN_0014e3f0(0x125, 0);
    }
    return cur;
}
