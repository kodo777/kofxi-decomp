#include "symbols.h"

typedef struct { char pad[0x48c]; unsigned a; char pad2[4]; unsigned b; } S16b700;

void FUN_0016b700(S16b700 *p) {
    unsigned v;
    p->b &= 0xFDFFF010;
    p->a &= 0x80800001;
    v = p->b;
    if (!(v & 0x800000)) {
        p->b = v & 0xFEFFFFFF;
    }
}
