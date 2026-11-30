/* NON-MATCHING best attempt: best 97.7%: head reg alloc unchanged (n/idx/tbl v1/a0/a1 vs a1/v1/a0, slt dest v1 vs v0, bnez vs bnezl); parked tier 20261127 tried: int n (97.7%), early return n<idx (80.1%, beqzl at+b), #pragma opt_common_subs off (worse, loop regs rotate + extra moves), static inline loop helper (worse, s1 spill), tbl assigned before n (97.7%, no effect); permuter candidate */
#include "symbols.h"

extern unsigned short *stage_getScriptSection(int idx);
extern float rand_gameUnitFloat(void);

/* FUN_00153370 0x153370, 176 bytes */
unsigned short FUN_00153370(unsigned short idx)
{
    unsigned short *p = stage_getScriptSection(0);
    unsigned short *tbl = p + 1;
    unsigned short n = p[0];
    int i;
    int k;
    unsigned short v = 0;

    if (n >= idx) {
        tbl += idx * 4;
        k = (short)(int)(4.0f * rand_gameUnitFloat());
        for (i = 0; i < 4; i++, k++) {
            v = tbl[k % 4];
            if (v != 0xffff) {
                break;
            }
        }
    }
    return v;
}
