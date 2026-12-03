#include "symbols.h"

/* actor_clearAnimFrameData 0x15ED20, 80 bytes */
/* desc: Clears the decoded frame bytes and flags of an animation work block. */
void actor_clearAnimFrameData(char *p)
{
    p[0x12] = 0;
    p[0x13] = 0;
    p[0x14] = 0;
    p[0x15] = 0;
    p[0x16] = 0;
    p[0x17] = 0;
    p[0x18] = 0;
    p[0x19] = 0;
    p[0x1a] = 0;
    p[0x1b] = 0;
    p[0x1c] = 0;
    p[0x1d] = 0;
    p[0x1e] = 0;
    p[0x1f] = 0;
    *(short *)(p + 0xe) = 0;
    *(short *)(p + 0x10) = 0;
}
