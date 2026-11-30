#include "symbols.h"

extern char *side_getSlot1ActorById(int v);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfSideObjBits1E 0x147460, 112 bytes */
/* desc: Script command that jumps when the halfword at +0x1E of the object returned by side_getSlot1ActorById has any of the given bits. */
int bullet_cmdJumpIfSideObjBits1E(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    unsigned short m = a[1];
    char *p = side_getSlot1ActorById(*(int *)(b + 220));
    if (*(unsigned short *)(p + 30) & m) {
        actor_requestScriptJump(b, v);
    }
    return 2;
}
