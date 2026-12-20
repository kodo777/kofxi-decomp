/* NON-MATCHING best attempt: no new gain: opt_dead_assignments off alone keeps 91.4%; explicit slot=r copy with common/dead/propagation pragmas drops to 74.4%/62.6% and 144/160 bytes. */
/* NON-MATCHING best attempt: best 91.4%: parked 2026-12-12 (3 attempts, rule-driven): remaining diff breaks rule step 2/3 coalescing, not creation order. Target colours (lowest first) r-copy a0 > ec a1 > p a2 > i a3, i.e. a separate copy of r (move a0,v0 before the loop) created after ec/p/i and coalesced with the call's arg0; ours never creates that copy (r stays in v0, copied at the call), so ec takes a0 and everything shifts down. Tried: i=0;p=s0 assigned before ec (no change 91.4), explicit slot=r copy after ec + s0+i*0x1c index (copy propagated away even with opt_common_subs off, addu order unchanged, 91.4), no p / pure index loop (strength reduction, 91.3, bnel operands swap). Next: opt_copy_propagation-style pragma or opt_dead_assignments off with slot copy, volatile-free way to keep the copy; addu v0,v0,s0 order still unexplained. Register-only: permuter */
#include "symbols.h"

extern char *side_getPointActor(int);
extern int actor_getPadSlot(int);
extern int pad_feedSlotCommand(int a, int b, int c, int d);

/* FUN_0016a6b0 0x16A6B0, 160 bytes */
#pragma push
#pragma opt_common_subs off
int FUN_0016a6b0(char *obj)
{
    char *s0 = side_getPointActor(*(int *)(obj + 0xdc));
    int r;
    int i;
    char *p;
    unsigned short ec;
    if (s0 == 0) {
        return 0;
    }
    r = actor_getPadSlot(*(int *)(obj + 0xdc));
    ec = *(unsigned short *)(s0 + 0xec);
    for (i = 0, p = s0; i < 2; i++, p += 0x1c) {
        if (*(unsigned short *)(p + 0x3ba) == ec) {
            r = pad_feedSlotCommand(r, 4, *(unsigned short *)(i * 0x1c + s0 + 0x3c6), 1);
            break;
        }
    }
    return r;
}
#pragma pop
