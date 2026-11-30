#include "symbols.h"

extern int side_getPointActor(int p);
extern int com_isMemberAttackInRange(int *p, int a);

/* com_checkMoveOpDone 0x1410D0, 352 bytes */
/* desc: Script op completion check that ends a move op on a detected threat, an opponent state flag or timer expiry, as selected
 * by the operand modulo 5. */
int com_checkMoveOpDone(int a0, int a1, int *a2)
{
    int m = a1 % 5;
    int *o = (int *)side_getPointActor(a2[55]);
    unsigned a;

    if (o == 0) {
        return 0;
    }
    a = ((unsigned)o[55] & 0xc) >> 2;
    switch (m) {
    case 0:
        break;
    case 1:
        if (a2[142] & 0x400) {
            return 1;
        }
        if (com_isMemberAttackInRange(a2, a)) {
            a2[133] = 1;
            a2[142] |= 0x400;
            return 1;
        }
        break;
    case 2:
        if (com_isMemberAttackInRange(a2, a)) {
            a2[130] = 0;
            a2[133] = 1;
            return 1;
        }
        break;
    case 3:
        if (a2[142] & 0x800) {
            return 1;
        }
        if (o[294] & 0x80) {
            a2[133] = 1;
            a2[142] |= 0x800;
            return 1;
        }
        break;
    case 4:
        if (o[294] & 0x80) {
            a2[130] = 0;
            a2[133] = 1;
            return 1;
        }
        break;
    }
    if (*(short *)((char *)a2 + 524) == 0) {
        a2[133] = 1;
        return 1;
    }
    return 0;
}
