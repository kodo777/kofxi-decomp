#include "symbols.h"

/* math_compareOp 0x1438C0, 192 bytes */
int math_compareOp(int a, int b, int op)
{
    switch (op) {
    case 0:
        if (a == b) return 1;
        break;
    case 1:
        if (a != b) return 1;
        break;
    case 2:
        if (a > b) return 1;
        break;
    case 3:
        if (a < b) return 1;
        break;
    case 4:
        if (a >= b) return 1;
        break;
    case 5:
        if (a <= b) return 1;
        break;
    case 6:
        return 1;
    }
    return 0;
}

/* desc: Script command that unconditionally stores its argument as the jump target at +0xf2. */
int bullet_cmdJump(unsigned short *src, char *dst)
{
    *(unsigned short *)(dst + 0xf2) = *src;
    return 1;
}
