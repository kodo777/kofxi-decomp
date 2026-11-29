#include "symbols.h"

extern int com_rollDecision(int);

/* com_chooseGuardCancel 0x13C530, 112 bytes */
/* desc: Rolls whether to cancel out of the current state and stores which of three cancel actions to use. */
int com_chooseGuardCancel(char *p)
{
    int r;
    if (com_rollDecision(3) == 0) {
        return 0;
    }
    r = com_pickWeightedChoice(1, 3);
    switch (r) {
    case 0:
        *(short *)(p + 576) = 0;
        break;
    case 1:
        *(short *)(p + 576) = 1;
        break;
    case 2:
        *(short *)(p + 576) = 2;
        break;
    }
    return 1;
}
