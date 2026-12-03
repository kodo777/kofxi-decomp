#include "symbols.h"

int actor_requestSpriteAnim(unsigned short a, int *b);

/* fx_opRequestAnimIfFlag2 0x143980, 64 bytes */
/* desc: Requests the sprite animation given by the argument when bit 2 of the work byte at 0x438 is set, then returns 1. */
int fx_opRequestAnimIfFlag2(unsigned short *a, char *b)
{
    if (*(unsigned char *)(b + 1080) & 2) {
        actor_requestSpriteAnim(*a, (int *)(b + 616));
    }
    return 1;
}
