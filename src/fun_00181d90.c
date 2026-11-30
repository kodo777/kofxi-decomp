#include "symbols.h"

typedef struct { char p0[2]; short s2; char p1[0x18]; int i1c; char p2[0x538 - 0x20]; unsigned f538; } S181d90;

/* desc: Succeeds when a falling actor reaches ground height 0x2A0, snapping it there and stopping vertical speed. */
int actor_branchCondLanded(S181d90 *p) {
    unsigned char c = 0;
    if (((p->f538 & 0xF0000) >> 16) == 4) {
        if (p->i1c <= 0) c = 1;
    } else if (p->i1c < 0) c = 1;
    if (c) {
        if (p->s2 >= 0x2A0) {
            p->s2 = 0x2A0;
            p->i1c = 0;
            return 1;
        }
    }
    return 0;
}
