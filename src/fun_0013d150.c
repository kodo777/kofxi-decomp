#include "symbols.h"

extern int com_getThreatRangeBand();
extern int com_getThreatRangeLimit();
extern int com_stepCounterRoll();
extern int com_stepJumpResponse(char *self, short *range, int op);
extern void com_applyGuardInput();

/* com_executeGuardResponse 0x13D150, 384 bytes */
/* desc: Once the attack is within range and height, carries out the chosen guard, roll or counter response. */
int com_executeGuardResponse(char *o, void *p)
{
    int a = com_getThreatRangeBand(o, p);
    int b = com_getThreatRangeLimit(o, p);
    if (*(int *)(o + 0x23c) & 0x800) {
        return 0;
    }
    if (!com_isThreatInHeightRange(o, p)) {
        return 0;
    }
    if (b < a) {
        return 0;
    }
    if (*(int *)(o + 0x490) & 0x2000) {
        if (*(short *)(o + 0x20c) == 0) {
            *(int *)(o + 0x23c) &= ~0x20;
            return 0;
        }
    }
    switch (*(short *)(o + 0x240)) {
    case 0:
        *(int *)(o + 0x23c) |= 0x200;
        com_applyGuardInput(2, o);
        *(int *)(o + 0x238) &= ~0x40;
        break;
    case 1:
        if (!com_stepCounterRoll(o, p)) {
            return 0;
        }
        break;
    case 2:
    case 3:
        if (!com_stepJumpResponse(o, p, *(short *)(o + 0x240) - 2)) {
            return 0;
        }
        break;
    case 4:
    case 5:
        if (!com_stepJumpResponse(o, p, *(short *)(o + 0x240) + 5)) {
            return 0;
        }
        break;
    }
    return 1;
}
