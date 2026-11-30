#include "symbols.h"

extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfFlags281 0x144550, 64 bytes */
/* desc: Script command that jumps when the byte at +0x281 has any of the given bits. */
int bullet_cmdJumpIfFlags281(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if ((unsigned char)b[641] & a[1]) {
        actor_requestScriptJump(b, v);
    }
    return 2;
}
