#include "symbols.h"

/* actor_clearLinkedPairs 0x17E850, 240 bytes */
/* desc: Zeroes the 32-entry table of linked actor pairs and its count. */
void actor_clearLinkedPairs(void)
{
    int i;
    Ent9bb860 *p;

    g_9bb858 = 0;
    i = 0;
    p = g_9bb860;
    do {
        p[0].a = 0; p[0].b = 0; p[0].c = 0; p[0].d = 0; p[0].e = 0; p[0].f = 0;
        p[1].a = 0; p[1].b = 0; p[1].c = 0; p[1].d = 0; p[1].e = 0; p[1].f = 0;
        p[2].a = 0; p[2].b = 0; p[2].c = 0; p[2].d = 0; p[2].e = 0; p[2].f = 0;
        p[3].a = 0; p[3].b = 0; p[3].c = 0; p[3].d = 0; p[3].e = 0; p[3].f = 0;
        p[4].a = 0; p[4].b = 0; p[4].c = 0; p[4].d = 0; p[4].e = 0; p[4].f = 0;
        p[5].a = 0; p[5].b = 0; p[5].c = 0; p[5].d = 0; p[5].e = 0; p[5].f = 0;
        p[6].a = 0; p[6].b = 0; p[6].c = 0; p[6].d = 0; p[6].e = 0; p[6].f = 0;
        p[7].a = 0; p[7].b = 0; p[7].c = 0; p[7].d = 0; p[7].e = 0; p[7].f = 0;
        i += 8;
        p += 8;
    } while (i < 32);
}
