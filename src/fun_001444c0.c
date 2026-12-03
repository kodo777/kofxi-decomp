#include "symbols.h"

extern int actor_requestScriptJump(char *p, unsigned short v);
extern int actor_isAnimEnd(char *p);

/* bullet_cmdJumpIfCount27B 0x1444C0, 144 bytes */
/* desc: Script command that jumps when bit 0x80 is set at +0x276 and the count byte at +0x27B has reached the argument. */
int bullet_cmdJumpIfCount27B(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    unsigned short n = a[1];
    char *q;
    if (n != 0) {
        n = n - 1;
    }
    q = b + 0x268;
    if (actor_isAnimEnd(q) != 0 && n <= *(unsigned char *)(q + 0x13)) {
        actor_requestScriptJump(b, v);
    }
    return 2;
}
