#include "symbols.h"

int FUN_00143850(Actor *p, unsigned short v) {
    if (v != 0xffff) {
        p->h0f2 = v;
    } else {
        p->b438 |= 4;
    }
    return 1;
}
