#include "symbols.h"

/* desc: Stores a pending script jump target, or sets bit 4 of b438 when the target is 0xFFFF. */
int actor_requestScriptJump(Actor *p, unsigned short v) {
    if (v != 0xffff) {
        p->jumpAnimId = v;
    } else {
        p->scriptCtrlFlags |= 4;
    }
    return 1;
}
