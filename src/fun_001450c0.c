#include "symbols.h"

extern char *actor_getOwnerActor(char *p);

/* bullet_cmdSetOwnerByteF7 0x1450C0, 112 bytes */
/* desc: Script command that sets byte +0xF7 (an anim script selector) and flag 0x40 on the owner for some object types, otherwise
 * on itself. */
int bullet_cmdSetOwnerByteF7(unsigned short *a, char *b)
{
    char *p;
    if (*(unsigned *)(b + 220) & 0x1E03C00) {
        p = actor_getOwnerActor(b);
        p[247] = *a;
        *(unsigned *)(p + 1176) |= 0x40;
    } else {
        b[247] = *a;
        *(unsigned *)(b + 1176) |= 0x40;
    }
    return 1;
}
