#include "symbols.h"

extern int *side_getMemberExtraTask();

/* side_getMemberExtraWork 0x162FC0, 48 bytes */
int side_getMemberExtraWork(void)
{
    int *p = side_getMemberExtraTask();
    return p ? p[4] : 0;
}
