#include "symbols.h"

/* actor_initAnimWork 0x15ED70, 32 bytes */
/* desc: Initialises an animation work block: script pointers, requested script id and frame data. */
void actor_initAnimWork(char *p)
{
    *(int *)p = 0;
    *(int *)(p + 4) = 0;
    *(int *)(p + 8) = 0;
    *(short *)(p + 12) = 0;
    *(char *)(p + 34) = 0;
    *(unsigned short *)(p + 32) = 0xffff;
    actor_clearAnimFrameData(p);
}
