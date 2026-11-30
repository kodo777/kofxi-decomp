#include "symbols.h"

extern char *side_getMemberActor(int p);
extern char *side_getPointActor(int p);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* fun_00148dc0 0x148DC0, 112 bytes */
/* desc: Script command that jumps when the owner or linked actor has either of bits 0x6000 set at +0x48C. */
int bullet_cmdJumpIfFlags48cBits6000(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    char *o;
    if (a[1] != 0) {
        o = side_getPointActor(*(int *)(b + 220));
    } else {
        o = side_getMemberActor(*(int *)(b + 220));
    }
    if (*(int *)(o + 1164) & 0x6000) {
        actor_requestScriptJump(b, v);
    }
    return 2;
}
