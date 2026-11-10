#include "symbols.h"
extern float FUN_0019f230(void);
/* FUN_0014d830 0x14D830, 208 bytes */
int FUN_0014d830(int a)
{
    unsigned char t = 5.0f * FUN_0019f230();
    if (t >= 5) t = 0;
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
