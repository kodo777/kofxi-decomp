#include "symbols.h"

extern char *side_getPointActor(int p);
extern char *side_getMemberActor(int p);
extern void actor_requestScriptJump(void *a, int b);

/* bullet_cmdJumpIfFlags48cBit20000 0x1496E0, 112 bytes */
/* desc: Script command that jumps when the owner or linked actor has bit 0x20000 set at +0x48C. */
int bullet_cmdJumpIfFlags48cBit20000(unsigned short *a, char *b)
{
    int s = a[0];
    char *o;
    if (a[1] != 0) {
        o = side_getPointActor(*(int *)(b + 220));
    } else {
        o = side_getMemberActor(*(int *)(b + 220));
    }
    if (*(int *)(o + 1164) & 0x20000) {
        actor_requestScriptJump(b, s);
    }
    return 2;
}
