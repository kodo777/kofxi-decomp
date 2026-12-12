#include "symbols.h"
extern unsigned char practice_forceCounterOnOwnComboStart(void *a, unsigned char b);
#include "actor.h"
#include "scene.h"

extern char *side_getPointActor(unsigned int id);
extern char *actor_getCharHitTable(unsigned short a, unsigned char b);
extern unsigned short side_getH12ByActor(int a);
extern unsigned short side_getH12(int a);
extern void side_setH12(int a, unsigned short v);

/* actor_applyHitEntry 0x17FED0, 416 bytes */
/* desc: Reads an entry from the other actor's character table, updates side flags and returns its animation id. */
short actor_applyHitEntry(Actor *a, unsigned char b, unsigned char c, unsigned short *out)
{
    char *p = side_getPointActor(a->id);
    int k = (unsigned char)p[0x378];
    short *e = (short *)(actor_getCharHitTable(a->charId, b) + c * 6);
    unsigned short f;
    unsigned char t;
    f = *out = e[0];
    side_setH12ByActor(a->id, side_getH12ByActor(a->id) | 0x10);
    side_setH12(a->id, side_getH12(a->id) & 0xfffb);
    side_setH12ByActor(a->id, side_getH12ByActor(a->id) & 0xffe7);
    if (f & 0x100) {
        return -1;
    }
    if (b == 0) {
        t = practice_forceCounterOnOwnComboStart(a, k);
        if (t == 3 || t == 4 || t == 6) {
            *(unsigned int *)(p + 0x530) |= 0x10000;
            g_sides[(a->id & 0xC) >> 2].flags0c |= 4;
            a->flags494 |= 0x400000;
        }
    }
    return e[2];
}
