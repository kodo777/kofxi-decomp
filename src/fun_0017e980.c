#include "symbols.h"


/* desc: Zeroes the two branch callback counts and their six-entry lists. */
void actor_clearBranchCallbacks(Actor *o) {
    o->branchCondCount = 0;
    o->branchCondAltCount = 0;
    o->branchCond[0] = 0;
    o->branchCondAlt[0] = 0;
    o->branchCond[1] = 0;
    o->branchCondAlt[1] = 0;
    o->branchCond[2] = 0;
    o->branchCondAlt[2] = 0;
    o->branchCond[3] = 0;
    o->branchCondAlt[3] = 0;
    o->branchCond[4] = 0;
    o->branchCondAlt[4] = 0;
    o->branchCond[5] = 0;
    o->branchCondAlt[5] = 0;
}
