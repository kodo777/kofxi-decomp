#include "symbols.h"

/* fx_opRequestAnim 0x156610, 48 bytes */
int actor_requestSpriteAnim(short a, int *b);
/* desc: Requests the sprite animation given by the argument byte on the work's animation state and returns 2. */
int fx_opRequestAnim(unsigned char *a, char *b)
{
    actor_requestSpriteAnim(*a, (int *)(b + 0x268));
    return 2;
}
