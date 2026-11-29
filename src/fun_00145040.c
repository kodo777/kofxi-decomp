#include "symbols.h"

extern char *side_getMemberExtraWork(int a, int b);

/* bullet_cmdSetMemberExtraJump 0x145040, 128 bytes */
/* desc: Script command that, on a step's first frame, sets the pending jump target in a side member's extra work. */
int bullet_cmdSetMemberExtraJump(unsigned char *a, char *b)
{
    if (((unsigned char *)b)[0x438] & 2) {
        unsigned short s = *(unsigned short *)(a + 2);
        char *r = side_getMemberExtraWork(*(int *)(b + 0xdc), a[0]);
        *(unsigned short *)(r + 0xf2) = s;
    }
    return 2;
}

/* desc: Script command that returns the delete-task result for object types matching an id mask, and otherwise continues. */
int bullet_cmdDeleteIfExtraType(void *unused, char *b)
{
    return (*(int *)(b + 0xdc) & 0x1e73c00) ? 32 : 0;
}
