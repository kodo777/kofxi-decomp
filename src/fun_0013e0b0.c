#include "symbols.h"
#include "actor.h"

/* desc: Maps two actor state bits to a movement direction code 0 or 1, or 2 when neither is set. */
int com_getStateMoveDirection(char *p) {
    int v = ((Actor *)p)->state;
    if (v & 0x20000000) return 0;
    if (v & 0x40000000) return 1;
    return 2;
}
