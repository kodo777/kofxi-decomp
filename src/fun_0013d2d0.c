#include "symbols.h"

extern int com_getThreatRangeBand(char *o, short *p);
extern void com_startComboOp(int a, char *o);

/* com_stepCounterRoll 0x13D2D0, 144 bytes */
/* desc: Starts the roll response once while the attacker is outside the closest range band, otherwise abandons the decision. */
int com_stepCounterRoll(char *o, short *p)
{
    int a;
    int b;
    if (com_getThreatRangeBand(o, p) <= 0) {
        a = *(int *)(o + 0x23c) & ~0x10;
        b = a & ~0x20;
        *(int *)(o + 0x23c) = a;
        *(int *)(o + 0x23c) = b;
        *(int *)(o + 0x23c) = b | 0x2000;
        return 0;
    } else {
        int f = *(int *)(o + 0x23c);
        if (!(f & 0x40)) {
            *(int *)(o + 0x23c) = f | 0x40;
            *(int *)(o + 0x214) = 1;
            com_startComboOp(3, o);
        }
        return 1;
    }
}
