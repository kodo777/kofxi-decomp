/* NON-MATCHING best attempt: best 95.4%: target has extra 'b end; nop; dead move v0,zero' before epilogue and sb not in b delay slot (ours 136 vs 140 bytes); tried early-return, return r/0 variants, local t=r->p (needed for lw order) */
#include "symbols.h"

typedef struct O158620 { char pad[0x10]; struct S158620 *p; } O158620;
typedef struct S158620 { char pad[0xdc]; unsigned dc; char pad2[0x59c - 0xe0]; unsigned char fl; } S158620;
typedef struct R158620 { char pad[0x10]; S158620 *p; } R158620;

extern R158620 *FUN_00164aa0(O158620 *, int, void *, int, int, int);
extern void FUN_001585d0(int *);

/* FUN_00158620 0x158620, 144 bytes */
R158620 *FUN_00158620(int a0, O158620 *o)
{
    S158620 *s = o->p;
    R158620 *r;
    if (!(s->fl & 0x10)) {
        r = FUN_00164aa0(o, 0, FUN_001585d0, 0, 0, 0);
        if (r) {
            S158620 *t = r->p;
            unsigned v = s->dc & 0x3f;
            t->dc = v;
            t->dc = v | 0x10000;
            s->fl |= 0x18;
            return r;
        }
        return r;
    }
    return 0;
}
