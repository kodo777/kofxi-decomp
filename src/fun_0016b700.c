#include "symbols.h"
#include "actor.h"

void FUN_0016b700(Actor *p) {
    unsigned v;
    p->flags494 &= 0xFDFFF010;
    p->state &= 0x80800001;
    v = p->flags494;
    if (!(v & 0x800000)) {
        p->flags494 = v & 0xFEFFFFFF;
    }
}
