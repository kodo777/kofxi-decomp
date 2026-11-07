/* NON-MATCHING best attempt: best 98.0%: only a missing redundant andi 0xff at the float->u8 join (branch offsets follow); tried switch case order, inline helper, intermediate u8 vars */
#include "symbols.h"
extern float FUN_0019f230(void);

static inline unsigned char pick(void)
{
    unsigned char v = (unsigned char)(unsigned int)(5.0f * FUN_0019f230());
    return v;
}

int FUN_0014d830(int a)
{
    unsigned char r = pick();
    unsigned char t;
    if (r >= 5) r = 0;
    t = r;
    t = (unsigned char)(t & 0xFF);
    switch (t) {
    case 0:
    case 1:
    case 2:
        a = (a & ~0xFFF) | (t | 0x200);
        break;
    default:
        a = -1;
        break;
    }
    return a;
}
