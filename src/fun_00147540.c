#include "symbols.h"

typedef struct { char pad[0x3f8]; int v3f8; char pad2[0x438 - 0x3fc]; unsigned char f438; } S147540;

/* desc: Script command that records the step's command pointer and sets the first-frame flag only when a step advance was
 * requested. */
int bullet_cmdBeginStep(int a, S147540 *p) {
    if (p->f438 & 4) {
        p->v3f8 = a;
        p->f438 &= 0xfb;
        p->f438 |= 2;
    } else {
        p->f438 &= 0xfd;
    }
    return 0x10;
}
