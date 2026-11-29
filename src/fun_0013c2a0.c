#include "symbols.h"

extern char *g_415ca8;
extern short com_getGuardDecisionTime(void);

/* com_updateGuardDecision 0x13C2A0, 336 bytes */
/* desc: Maintains the guard decision timer against an attacker, choosing and then executing a response. */
int com_updateGuardDecision(char *a, char *b)
{
    unsigned char t;
    *(short *)(a + 0x246) -= 1;
    t = *(unsigned char *)(b + 0x204);
    if ((t >= 0x78 && t <= 0x7F) || (t >= 0x8C && t <= 0x98) || (t >= 0xD8 && t <= 0xDD) || t == 0xBF) {
        *(int *)(a + 0x23C) |= 0x800;
    } else {
        *(int *)(a + 0x23C) &= ~0x800;
    }
    g_415ca8 = b;
    if (!(*(int *)(a + 0x23C) & 0x20)) {
        if (*(short *)(a + 0x246) <= 0) {
            *(int *)(a + 0x23C) &= ~0x10;
        }
        if (!(*(int *)(a + 0x23C) & 0x10)) {
            *(int *)(a + 0x23C) |= 0x10;
            *(short *)(a + 0x246) = com_getGuardDecisionTime();
            com_chooseGuardResponse(a, b);
        }
    }
    if (*(int *)(a + 0x23C) & 0x20) {
        if (*(short *)(a + 0x246) <= 0) {
            *(int *)(a + 0x23C) &= ~0x20;
        }
        if (com_executeGuardResponse(a, b) != 0) {
            return 1;
        }
    }
    return 0;
}
