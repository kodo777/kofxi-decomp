#include "symbols.h"

/* FUN_00156610 0x156610, 48 bytes */
int actor_requestSpriteAnim(short a, int *b);
int FUN_00156610(unsigned char *a, char *b)
{
    actor_requestSpriteAnim(*a, (int *)(b + 0x268));
    return 2;
}
