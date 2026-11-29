#include "symbols.h"

extern int com_getThreatRangeBand(void);
extern void com_inputAttackButton(void *a, void *b);

/* desc: Counts down and issues the chosen counter attack input, abandoning it if the target is in the closest range band. */
int com_stepCounterAttack(char *self, int unused, void *p) {
    int a;
    int b;
    if (com_getThreatRangeBand() <= 0) {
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
    com_inputAttackButton(p, self);
    if (*(short *)(self + 0x20c) == 0) {
        *(int *)(self + 0x214) = 1;
    }
    return 1;
}
