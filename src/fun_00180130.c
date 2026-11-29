#include "symbols.h"

void FUN_00180130(Actor *p) {
    int f = p->i530;
    if (f & 0x400) {
        p->flags494 |= 0x1600;
    } else if (f & 0x800) {
        p->flags494 |= 0x1a00;
    }
}
