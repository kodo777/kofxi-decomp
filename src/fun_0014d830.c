#include "symbols.h"
extern float rand_gameUnitFloat(void);
/* FUN_0014d830 0x14D830, 208 bytes */
int FUN_0014d830(int a)
{
    unsigned char t = 5.0f * rand_gameUnitFloat();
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
