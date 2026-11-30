#include "symbols.h"

/* actor_requestSpriteAnim 0x15EF60, 32 bytes */
/* desc: Stores a new animation index in the sprite animation state and sets its change-request flag. */
int actor_requestSpriteAnim(short a, int *b)
{
    ((short *)b)[6] = a;
    b[2] |= 8;
    return 0;
}
