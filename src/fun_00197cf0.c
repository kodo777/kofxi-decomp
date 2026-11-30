#include "symbols.h"
#include "scene.h"

extern char *actor_getCharHitTable();
extern unsigned char D_365BC0[];

/* actor_checkLinkSwap 0x197CF0, 272 bytes */
/* desc: returns 0 when a side member's current box type and character hit table entry qualify it for a link swap, else -1 */
int actor_checkLinkSwap(int a, int b)
{
    int f = *(int *)((char *)&g_sides[0].w64[1] + a * 0x248);
    int g = ((int *)((char *)&g_sides[0].w64[2] + a * 0x248))[b];
    char *m = ((char **)((char *)&g_sides[0].memberPtr + a * 0x248))[b];
    char *o;
    char *q;
    char *r;
    unsigned char k;
    unsigned char *t;
    if (f == 0 || g == 0 || m == 0)
        return -1;
    o = *(char **)(m + 0x10);
    q = o + 0x314;
    if (*(unsigned char *)(o + 0x3a6) != 0)
        return -1;
    r = q + 0x48;
    k = *(unsigned char *)(q + 0x49) - 0x70;
    if (k > 15)
        return -1;
    t = (unsigned char *)actor_getCharHitTable(*(unsigned short *)(*(char **)(r + 8) + 0xea), 2);
    return -(short)(((unsigned char)(D_365BC0[(unsigned char)(t[k] + 0x80)] - 19)) >= 84);
}
