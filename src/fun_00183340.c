#include "symbols.h"

/* com_isAttackInRange 0x183340, 560 bytes */
/* desc: Tests whether the first actor's current attack can reach the second, comparing their X distance with the limit for the
 * move's range band. */
int com_isAttackInRange(char *a, char *b)
{
    unsigned short d;
    unsigned char k;
    unsigned char t;
    unsigned char s;
    int f = *(int *)(a + 0x49c);

    if (!(f & 0x800) && (!(f & 0x400) || (*(int *)(b + 0x494) & 0x200)) &&
        (*(int *)(a + 0x490) & 1) && !(*(int *)(b + 0x48c) & 0x6000)) {
        d = math_fabsf(*(short *)a - *(short *)b);
        s = com_getMoveRangeLimit(*(unsigned char *)(a + 0x204));
        k = actor_getAnimAttrType(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7), *(unsigned short *)(a + 0xec));
        t = k & 0xf0;
        switch (s) {
        case 0:
            switch (t) {
            case 0x70:
            case 0x60:
            case 0x50:
            case 0x40:
            case 0x30:
                if (d < 480) return 1;
                break;
            case 0x20:
                if (d < 394) return 1;
                break;
            case 0x10:
            case 0:
                return 1;
            }
            break;
        case 1:
            if (d < 88) return 1;
            break;
        case 2:
            if (d < 191) return 1;
            break;
        case 3:
            if (d < 288) return 1;
            break;
        case 4:
            if (d < 484) return 1;
            break;
        case 5:
            return 1;
        case 6:
            break;
        }
    }
    return 0;
}
