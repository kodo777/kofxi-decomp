#include "symbols.h"

/* director_getSpriteDepth 0x322E60, 80 bytes */
/* desc: Returns the depth value of a sprite slot within the given bank. */
float director_getSpriteDepth(int a, int b)
{
    int k = FUN_00322ae0(b);
    return g_1dc9420[k + a].f;
}
