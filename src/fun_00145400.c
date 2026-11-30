#include "symbols.h"

extern int FUN_00142270(char *p);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfOwnerFlag270Bit20 0x145400, 96 bytes */
/* desc: Script command that jumps when the owner has flag 0x20 at +0x270. */
int bullet_cmdJumpIfOwnerFlag270Bit20(unsigned short *a, char *b)
{
    unsigned short t = a[0];
    if (*(unsigned *)(FUN_00142270(b) + 624) & 0x20) {
        actor_requestScriptJump(b, t);
    }
    return 1;
}
