#include "symbols.h"

extern unsigned char *side_getOpponentPointTask(void *p);

/* fun_001822c0 0x1822C0, 112 bytes */
/* desc: Branch condition that sets contact bit 0x20000 and succeeds when the opponent point actor is missing or has flags494 bit 1
 * set. */
int actor_branchCondOpponentFlag1(unsigned char *p)
{
    unsigned char *q;
    *(unsigned int *)(p + 0x530) |= 0x20000;
    q = *(unsigned char **)(side_getOpponentPointTask(*(void **)(p + 0xDC)) + 0x10);
    if (q == 0) {
        return 1;
    }
    return (*(unsigned int *)(q + 0x494) & 1) != 0;
}

/* desc: Callback that always succeeds, placed among the branch conditions. */
int actor_branchCondAlways(void)
{
    return 1;
}

/* desc: identical body to actor_branchCondAlways; always succeeds. */
int actor_branchCondAlways_2(void)
{
    return 1;
}
