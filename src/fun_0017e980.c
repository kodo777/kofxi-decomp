#include "symbols.h"

typedef struct {
    char pad[0x540];
    char a;
    char pad1[3];
    int b[6];
    char c;
    char pad2[3];
    int d[6];
} Obj17e980;

/* desc: Zeroes the two branch callback counts and their six-entry lists. */
void actor_clearBranchCallbacks(Obj17e980 *o) {
    o->a = 0;
    o->c = 0;
    o->b[0] = 0;
    o->d[0] = 0;
    o->b[1] = 0;
    o->d[1] = 0;
    o->b[2] = 0;
    o->d[2] = 0;
    o->b[3] = 0;
    o->d[3] = 0;
    o->b[4] = 0;
    o->d[4] = 0;
    o->b[5] = 0;
    o->d[5] = 0;
}
