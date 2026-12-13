#include "symbols.h"

extern int com_getThreatRangeBand(char *o, short *p);
extern void com_startJumpOp(void *a, void *b);

/* desc: Counts down and feeds the chosen jump response (com_startJumpOp operand 0, 1, 9 or 10: jump up / forward, super jump up /
 * forward) to get over an incoming attack, abandoning it if the threat is in the closest range band. */
int com_stepJumpResponse(char *self, short *range, void *p) {
    int a;
    int b;
    if (com_getThreatRangeBand(self, range) <= 0) {
        a = *(int *)(self + 0x23c) & ~0x10;
        b = a & ~0x20;
        *(int *)(self + 0x23c) = a;
        *(int *)(self + 0x23c) = b;
        *(int *)(self + 0x23c) = b | 0x2000;
        return 0;
    }
    if (!(*(int *)(self + 0x23c) & 0x40)) {
        *(int *)(self + 0x23c) |= 0x40;
        *(short *)(self + 0x20c) = 5;
        *(int *)(self + 0x214) = 1;
    }
    if (*(short *)(self + 0x20c) > 0) {
        *(short *)(self + 0x20c) = *(short *)(self + 0x20c) - 1;
    } else {
        *(short *)(self + 0x20c) = 0;
    }
    com_startJumpOp(p, self);
    if (*(short *)(self + 0x20c) == 0) {
        *(int *)(self + 0x214) = 1;
    }
    return 1;
}
