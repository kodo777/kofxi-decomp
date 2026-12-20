/* NON-MATCHING best attempt: no gain: opt_dead_assignments off, v0/v1/v2 type changes, struct-copy probe and moving v2 load all keep 99.1% or worse; 3-cycle v0/v2/o (s7/s0/s4) unchanged. */
/* NON-MATCHING best attempt: no new gain: opt_dead_assignments/propagation/common_subs/fold/strength/no_branch/reposition/optimization4 alone and dead+prop all stay 99.1%. */
/* NON-MATCHING best attempt: best 99.1%: same 3-cycle v0/v2/o (ours s4/s7/s0, target s7/s0/s4); target regs follow pure creation order v0>v1>f>o>r>one>m>v2 (s7..s0) but ours is spill-cost driven (o cost 45). Tried 2026-12-15: all decls uninitialised in order v0,v1,f,o,r,one,m,v2 97.2% (o got s3); same with r/one/m initialised 97.2%; (unsigned short) cast on v2 call arg no change; v2 declared last (after o, assigned v2=p[2] after decls) 99.1% and colorsolve then says v2 cost +1 suffices (instead of o cost -43) -> find a free extra use/def of v2; dead init v2=0 no effect (removed before costing). Untested: opt_dead_assignments off with v2 last, extra v2 use in a hotter block, struct copy of p. */
#include "symbols.h"

extern char *actor_getOwnerActor(int a);
extern void actor_requestScriptJump(char *a, unsigned short b);

/* FUN_00147c80 0x147c80, 608 bytes */
int FUN_00147c80(unsigned short *p, int b)
{
    unsigned short v0 = p[0];
    unsigned short v1 = p[1];
    unsigned short f;
    unsigned char r = 0;
    unsigned char one = 0;
    unsigned short m = 0;
    char *o;
    unsigned short v2;

    v2 = p[2];
    f = p[3];
    o = actor_getOwnerActor(b);

    if (f < 2u) {
        r = 1;
    } else {
        if (f & 1) one = 1;
        if (f & 2) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if (!(actor_getAnimAttrType(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff))
                    m |= 2;
            }
        }
        if (f & 4) {
            if (*(int *)(o + 0x494) & 1) {
                m |= 4;
                r = 1;
            }
        }
        if (f & 8) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if ((actor_getAnimAttrType(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff) == 0x50)
                    m |= 8;
            }
        }
        if (f & 0x10) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if ((actor_getAnimAttrType(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff) == 0x30)
                    m |= 0x10;
            }
        }
        if (f & 0x20) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if ((actor_getAnimAttrType(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff) == 0x40)
                    m |= 0x20;
            }
        }
        if (one) {
            if ((unsigned short)(m | 1) == f)
                r = 1;
        } else {
            if (m & f)
                r = 1;
        }
    }
    if (r) {
        if (*(int *)(o + 0x490) & 0x2000) {
            actor_requestScriptJump(o, v2);
        } else if (*(int *)(o + 0x48c) & 8) {
            actor_requestScriptJump(o, v1);
        } else {
            actor_requestScriptJump(o, v0);
        }
    }
    return 4;
}
