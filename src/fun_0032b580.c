#include "symbols.h"

extern int FUN_001559f0(int a);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* fun_0032b580 0x32B580, 96 bytes */
/* desc: Script opcode that requests a jump when bit 0x10 of the parent's animation flags is set. */
int obj_scriptOpJumpIfParentAnimFlag10(unsigned short *a, char *b, int c)
{
    unsigned short v = *a;
    if (*(unsigned short *)(FUN_001559f0(c) + 0x12c) & 0x10) {
        actor_requestScriptJump(b, v);
    }
    return 1;
}
