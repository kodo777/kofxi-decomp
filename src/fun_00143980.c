#include "symbols.h"

int actor_requestSpriteAnim(unsigned short a, int *b);

/* FUN_00143980 0x143980, 64 bytes */
int FUN_00143980(unsigned short *a, char *b)
{
    if (*(unsigned char *)(b + 1080) & 2) {
        actor_requestSpriteAnim(*a, (int *)(b + 616));
    }
    return 1;
}
