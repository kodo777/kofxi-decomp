#include "symbols.h"

extern char *side_getMemberActor(int p);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfOwnerBits484 0x149860, 112 bytes */
/* desc: Script command that jumps when the owner's halfword at +0x484 has any of the given bits. */
int bullet_cmdJumpIfOwnerBits484(unsigned short *a, char *b)
{
    unsigned short x = a[0];
    unsigned short m = a[1];
    char *o = side_getMemberActor(*(int *)(b + 220));
    if (*(unsigned short *)(o + 1156) & m) {
        actor_requestScriptJump(b, x);
    }
    return 2;
}
