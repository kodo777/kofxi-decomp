/* NON-MATCHING best attempt: best 62.0%: flag-test else-if chain (0x80->0x21,0x100->0x20,0x200 keeps default,0x400->0x22, dead 0x800 test); long v/a gives daddiu; target emits beqz+delay-slot daddiu a1,33 and b-to-merge empty branches that ours folds; tried nested ifs (9%), default-init, per-branch assign (62%) */
#include "symbols.h"

typedef struct { char pad[0x48c]; unsigned flags; } F48C;

/* FUN_0014da40 0x14DA40, 112 bytes */
long FUN_0014da40(long a, F48C **p)
{
    unsigned f = (*p)->flags;
    long v;
    if (f & 0x80) {
        v = 0x21;
    } else if (f & 0x100) {
        v = 0x20;
    } else if (f & 0x200) {
        v = 0x21;
    } else if (f & 0x400) {
        v = 0x22;
    } else if (f & 0x800) {
        v = 0x21;
    } else {
        v = 0x21;
    }
    return (a & ~0xFFF) | ((v & 0xFF) | 0x100);
}
