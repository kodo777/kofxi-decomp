#include "symbols.h"
#include "actor.h"

int FUN_0013e0b0(char *p) {
    int v = ((Actor *)p)->state;
    if (v & 0x20000000) return 0;
    if (v & 0x40000000) return 1;
    return 2;
}
