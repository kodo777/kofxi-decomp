#include "symbols.h"

/* desc: Script command that enables owner-conditional branch 0x20 and stores its target at +0x41E. */
int bullet_cmdSetOwnerBranch20(unsigned short *a, char *b) {
    *(unsigned int *)(b + 0x410) |= 0x20;
    *(unsigned short *)(b + 0x41E) = *a;
    return 1;
}
