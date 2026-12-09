/* NON-MATCHING best attempt: best 97.6% (was 90.9%): layout now exact via 'if (i==0) { if (tbl[i]>=a) return 1; } else { if (!(i<20)) return 0; if (tbl[i-1]<a) { if (tbl[i]>=a) return 1; } } return 0;' -- the '!(i<20)' early return gives slti v0 + bnez, else-branch + one shared return 0 avoids xori folding. Remaining: the two 'tbl[i] >= a' compares put slt in v0 instead of at (and i==0 block regs v1/a1 vs v0/v1, andi in place on a0); '!(tbl[i] < a)' same bytes. Untried: int a with (a & 0xff) local, short-circuit && form under i<20, separate result var for the tbl[i] compare */
#include "symbols.h"

/* com_isScriptOpInGroup 0x13E750, 160 bytes */
int com_isScriptOpInGroup(unsigned char a, int i)
{
    if (i == 0) {
        if (!(g_comOpGroupLast[i] < a)) {
            return 1;
        }
    } else {
        if (!(i < 20)) {
            return 0;
        }
        if (g_comOpGroupLast[i - 1] < a) {
            if (!(g_comOpGroupLast[i] < a)) {
                return 1;
            }
        }
    }
    return 0;
}
