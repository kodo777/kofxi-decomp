/* NON-MATCHING best attempt: best 90.9% (retry 3 attempts: 90.7/81.8/76.8%): tried tbl[i-1] instead of g_3dcb6c (same bytes, layout unchanged), inverted 'if (a > tbl) return 0; return 1' (folds to xori), nested ifs under i<20 (slti still goes to at not v0, missing explicit 'b end; v0=0' block for i>=20). Untried: result variable for i<20, switch/goto layout, int a & 0xff with separate locals */
#include "symbols.h"

/* FUN_0013e750 0x13E750, 160 bytes */
int FUN_0013e750(unsigned char a, int i)
{
    if (i == 0) {
        if (g_3dcb70[i] >= a) {
            return 1;
        }
    } else if (i < 20) {
        if (g_3dcb70[i - 1] < a) {
            if (g_3dcb70[i] >= a) {
                return 1;
            }
        }
    }
    return 0;
}
