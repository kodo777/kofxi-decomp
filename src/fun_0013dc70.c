#include "symbols.h"

extern char *side_getPointActor(int p);
extern int com_isMemberAttackInRange(char *o, int v);

/* com_getSituationIndex 0x13DC70, 144 bytes */
/* desc: Builds a 0-7 index from own airborne state, opponent airborne state and presence of an opposing projectile. */
int com_getSituationIndex(char *a)
{
    char *o = side_getPointActor(*(int *)(a + 0xdc));
    int r;
    unsigned int f;
    if (o == 0) {
        return 0;
    }
    f = (*(unsigned int *)(o + 0xdc) & 0xc) >> 2;
    r = 0;
    if (*(unsigned int *)(a + 0x490) & 0x2000) {
        r += 4;
    }
    if (*(unsigned int *)(o + 0x490) & 0x2000) {
        r += 2;
    }
    if (com_isMemberAttackInRange(a, f)) {
        r += 1;
    }
    return r;
}
