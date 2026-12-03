#include "symbols.h"

extern int actor_initSpriteLayer(char *p);
extern void actor_resetSpriteLayer(char *p);

/* desc: Initialises an array of sprite layer records and the sub-record at offset 0x18 of each. */
int actor_initSpriteLayers(char *p, int n)
{
    int i = 0;
    char *q = p;
    int cnt = n;
    if (cnt > 0) {
        do {
            actor_initSpriteLayer(q);
            actor_resetSpriteLayer(q + 0x18);
            i++;
            q += 0x28;
        } while (i < cnt);
    }
    return 0;
}
