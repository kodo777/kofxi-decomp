/* NON-MATCHING best attempt: best 91.4%: break form + #pragma opt_common_subs off (91.0->91.4, moves r copy after the loop-head). left: target copies r to a0 before loop (move a0,v0), ec a1, p a2, i a3; ours ec a0, i a2, p a1, r copied at call; index addu operand order (v0,s0 vs s0,v0). Tried: return-in-loop with plain index (89.2), hoisted ec local (no change 91.4), earlier struct array view (88.2), scoped copy + do-while (89.7). Register-only: permuter */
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
