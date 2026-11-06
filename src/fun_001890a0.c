#include "symbols.h"
#include "actor.h"

int FUN_001890a0(int *p) {
    if (((Actor *)p)->state & 0x1F787FE1) {
        return -1;
    }
    if (((Actor *)p)->flags490 & 3) {
        return -1;
    }
    return -((((Actor *)p)->flags494 & 0x08000400) != 0);
}
