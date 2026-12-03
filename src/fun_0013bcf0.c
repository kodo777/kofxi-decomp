#include "symbols.h"

extern int *side_getPointActor(int p);
extern void com_tryRecoveryRoll(int *a);
extern void com_chooseShiftPartner(int *a);
extern void com_doShiftChange(int *a);
extern int g_415c70;

/* com_updateSpecialStates 0x13BCF0, 400 bytes */
/* desc: Handles special partner states that override the normal script and returns 1 when the frame is consumed. */
int com_updateSpecialStates(int *a)
{
    int *p = side_getPointActor(a[55]);
    if (p == 0) {
        return 1;
    }
    if (p[294] & 0x4000) {
        if (!(a[143] & 2)) {
            if (a[293] & 1) {
                a[143] |= 2;
                com_trySpecialStateCommand(a);
            }
        }
        a[130] = 0;
        return 1;
    }
    a[143] &= ~2;
    if (a[294] & 0x2000) {
        if (!(a[143] & 1)) {
            if (a[7] < 0) {
                a[143] |= 1;
                com_tryRecoveryRoll(a);
            }
        }
        a[130] = 0;
        return 1;
    }
    a[143] &= ~1;
    if (a[293] & 0x80) {
        com_tryRandomDirection(a);
        return 1;
    }
    if (g_415c70) {
        if ((a[293] & 1) || (a[293] & 0x400)) {
            if (!(a[143] & 0x4000)) {
                a[143] |= 0x4000;
                com_chooseShiftPartner(a);
            }
            if (a[143] & 0x8000) {
                com_doShiftChange(a);
                return 1;
            }
        } else {
            a[143] &= ~0x4000;
            a[143] &= ~0x8000;
        }
    }
    return 0;
}
