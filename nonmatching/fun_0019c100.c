/* NON-MATCHING best attempt: best 73.3%: '#pragma opt_rebuildconditionals off' + 'int r=1; if(g!=r){ if(g!=0) return -1; return 0; } return r;' (char return). Polarity and the ==0 path (beqzl + moved move v0,0 + retarget past b) now match. Remaining: the ==1 path has no dsll32/dsra32 block, so the beq goes straight to the jr tail. Rule 3 then gives beq+nop (the target's first instruction is a branch), not beql + moved dsll32 (rule 2, one predecessor), and the -1 block's 'b end' disappears. Need a non-folded char conversion of the constant-1 register in the ==1 path only. Tried this phase: signed char r=1 + if-chain without pragma 63.3% (sltu/negu fold); same with pragma 51.7% (wrong polarity, no extension). Next: r as long/unsigned/volatile local, or 'return (char)r' with r taken from the compare register. */
#include "symbols.h"

#pragma push
#pragma opt_rebuildconditionals off
/* FUN_0019c100 0x19C100, 48 bytes */
char FUN_0019c100(void)
{
    int r = 1;

    if (g_9bd4f8 != r) {
        if (g_9bd4f8 != 0) {
            return -1;
        }
        return 0;
    }
    return r;
}
#pragma pop
