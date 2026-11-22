/* NON-MATCHING best attempt: best 83.3%: real diff is not just a0/v1: target switches on a separate copy (v1=a0&0xff) of the clamped idx (a0), testing 2,1,0 in order with case-2 beql entry; ours coalesces idx and switch value into v1 and tests 0 first (beqzl). Tried (parked retry): inline helper u8 param for clamp+switch (81.4%), inline helper for switch only (81.4%), unsigned int idx with u8 casts (83.3%). Untried: struct/global u8 field for idx, permuter */
#include "symbols.h"

extern float FUN_0019f230(void);

/* FUN_0014d900 0x14D900, 224 bytes */
int FUN_0014d900(int a)
{
    unsigned char n = 5.0f * FUN_0019f230();
    unsigned int i = (unsigned char)n;
    if ((int)i >= 5) {
        i = 0;
    }
    switch ((unsigned char)i) {
    case 2:
    case 1:
    case 0:
        a = (a & ~0xFFF) | (unsigned char)((unsigned char)i + 3) | 0x200;
        break;
    default:
        a = -1;
        break;
    }
    return a;
}
