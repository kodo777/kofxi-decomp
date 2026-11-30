#include "symbols.h"

/* director_getSpriteDepth 0x322E60, 80 bytes */
/* desc: Returns the depth value of a sprite slot within the given bank. */
float director_getSpriteDepth(int a, int b)
{
    int k = director_getBankSpriteBase(b);
    return g_1dc9420[k + a].f;
}
