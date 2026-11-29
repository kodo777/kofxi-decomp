/* NON-MATCHING best attempt: best 95.3%: saved switch form unchanged (case 3 r=0;break -> move in b slot, target 'move v0,zero; b end; nop'). Tried without gain: if(c==3||c==2) return 0 before switch (81.6%), case 2 r=0;break + case 3 return 0 (95.3%), case 3 r=c-3 (93.5%, not folded, slot filled with dsra32), case 3 r=0;return r (95.3%), #pragma opt_repositioncode on (95.3%), case 3 if(a) r=0; else r=0 (95.3%). Untried: int r, goto into case 3 from elsewhere, opt_* pragmas other than repositioncode/no_branch_likely, permuter */
#include "symbols.h"

extern int actor_getAttackParam(int, int, int);

/* FUN_0018c090 0x18C090, 144 bytes */
short FUN_0018c090(int a, int b, int c)
{
    short r;

    switch (c) {
    case 0:
        r = actor_getAttackParam(a, b, 6);
        break;
    case 1:
        r = actor_getAttackParam(a, b, 7);
        break;
    case 2:
        return 0;
    case 3:
        r = 0;
        break;
    default:
        r = actor_getAttackParam(a, b, 6);
        break;
    }
    return r;
}
