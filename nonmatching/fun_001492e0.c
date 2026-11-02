/* NON-MATCHING best attempt: best 92.3%: only differs by an unused 'move t0,a1' (target uses non-likely beqz, ours beqzl+ld ra in delay slot); tried if/else swap, local copy of q, ternary arg, early return */
#include "symbols.h"

extern int FUN_00160f80(int a, int idx, int x, int y);

/* FUN_001492e0 0x1492E0, 96 bytes */
int FUN_001492e0(unsigned short *p, unsigned char *q)
{
    if (q[0x438] & 2) {
        if (*p != 0) {
            FUN_00160f80(2, 1, 0, 0);
        } else {
            FUN_00160f80(1, 1, 0, 0);
        }
    }
    return 1;
}
