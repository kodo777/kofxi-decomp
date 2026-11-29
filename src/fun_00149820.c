#include "symbols.h"

extern int side_getMemberActor(int a);

/* bullet_cmdSetOwnerBits488 0x149820, 64 bytes */
/* desc: Script command that sets the given bits in the owner's halfword at +0x488. */
int bullet_cmdSetOwnerBits488(unsigned short *a, char *b)
{
    unsigned short *p = (unsigned short *)(side_getMemberActor(*(int *)(b + 220)) + 1160);
    *p |= *a;
    return 1;
}
