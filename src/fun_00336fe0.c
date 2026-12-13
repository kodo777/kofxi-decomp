#include "symbols.h"

extern void com_forceGuard(char *o);
extern int com_canShiftToPartner(char *o, int a);
extern void com_startComboOp(int a, char *o);
extern unsigned char side_getShiftTarget(char *o, int a);
extern void practice_applyDummyAction(char *o);


/* practice_updateDummy 0x336FE0, 592 bytes */
/* desc: In practice mode drives the dummy according to its options and tells the caller whether normal computer control should
 * run. */
int practice_updateDummy(char *o)
{
    if (g_gameMode != 8) return 1;
    if (g_9e9738 || g_9bd590) return 0;
    if (g_practice.o0 == 0) {
    if (g_practice.o1 == 11) return 1;
    practice_applyDummyAction(o);
    if (g_practice.o2 == 7) return 1;
    switch (g_practice.o4) {
    case 1:
        switch (g_practice.o1) {
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
            break;
        default:
            if (g_1d4d918 & 4) com_forceGuard(o);
            break;
        }
        break;
    case 3:
        com_forceGuard(o);
        break;
    case 5: case 6:
        if (!(*(int *)(o + 1172) & 0x400)) com_forceGuard(o);
        break;
    case 2:
        if (g_1dde8d8 > 0) {
            g_1dde8d8 = g_1dde8d8 - 1;
            com_forceGuard(o);
        }
        break;
    case 7:
        if (*(int *)(o + 1172) & 1) {
            if (g_9bda70 & 1) {
                if (side_getShiftTarget(o, 0) != 255) {
                    if (com_canShiftToPartner(o, 0)) {
                        *(int *)(o + 532) = 1;
                        com_startComboOp(9, o);
                    }
                }
            } else {
                if (side_getShiftTarget(o, 1) != 255) {
                    if (com_canShiftToPartner(o, 1)) {
                        *(int *)(o + 532) = 1;
                        com_startComboOp(10, o);
                    }
                }
            }
        }
        break;
    }
    return 0;
    }
    return 1;
}
