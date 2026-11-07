/* NON-MATCHING best attempt: best 83.3%: u8 rand index (5.0f*FUN_0019f230 cast u8, clamp>=5->0, switch 2/1/0) ; target keeps clamped idx in a0 vs ours v1 (register alloc); tried if-chain (range-folded), switch, local copies */
#include "symbols.h"

extern float FUN_0019f230(void);

/* FUN_0014d900 0x14D900, 224 bytes */
int FUN_0014d900(int a)
{
    unsigned char k;
    unsigned char m;
    unsigned char n = (unsigned char)(5.0f * FUN_0019f230());
    int t = n;
    m = t;
    if (m >= 5) {
        m = 0;
    }
    k = m;
    switch (k) {
    case 2:
    case 1:
    case 0:
        a = (a & ~0xFFF) | (unsigned char)(m + 3) | 0x200;
        break;
    default:
        a = -1;
        break;
    }
    return a;
}
