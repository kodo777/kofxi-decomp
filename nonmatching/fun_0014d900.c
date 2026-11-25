/* NON-MATCHING best attempt: best 98.8%: #pragma opt_dead_code off + switch cases written 0,1,2 (not 2,1,0; CW emits compares in reverse order, gives target's 2,1,0 beql order) + parenthesised ((u8)(i+3) | 0x200): 83.3 -> 89.2 -> 98.8%. Left: register-only v0/v1 swap in the case body (target holds u8(i)+3 in v0 and the -0x1000 mask in v1; ours the other way). Temp t for the low bits: no change. If-chain instead of switch: 73.6%. Next: opt_common_subs off, a & 0xFFFFF000 / operand order, permuter (register-only) */
#include "symbols.h"

extern float FUN_0019f230(void);

/* FUN_0014d900 0x14D900, 224 bytes */
#pragma push
#pragma opt_dead_code off
int FUN_0014d900(int a)
{
    unsigned char n = 5.0f * FUN_0019f230();
    unsigned int i = (unsigned char)n;
    if ((int)i >= 5) {
        i = 0;
    }
    switch ((unsigned char)i) {
    case 0:
    case 1:
    case 2:
        {
            int t = (unsigned char)((unsigned char)i + 3) | 0x200;
            a = (a & ~0xFFF) | t;
        }
        break;
    default:
        a = -1;
        break;
    }
    return a;
}
#pragma pop
