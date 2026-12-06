#include "symbols.h"
#include "scene.h"

extern void actor_startPartnerAnim(void *p);
extern void actor_updateFlagHandlers(void *p);
extern int actor_runPartnerStateChecks(void *p, int a);
extern int side_getH12(int a);
extern int charRes_get(int a);

/* actor_updatePartner 0x1860F0, 304 bytes */
/* desc: Per-frame update of a partner actor: refreshes its character resources if requested, runs pre-update, state checks and
 * flag handlers. */
void actor_updatePartner(void *arg0)
{
    unsigned a0;
    unsigned idx;
    int e0;
    unsigned short m;
    Actor *s1;
    short a1;
    short r;

    a0 = (*(Actor **)((char *)arg0 + 0x10))->id;
    idx = (a0 & 0xc) >> 2;
    s1 = *(Actor **)((char *)side_getMemberTask(a0) + 0x10);
    if (s1->flags498 & 0x08000000) {
        if (s1->animId == 0) {
            e0 = *(int *)((char *)s1 + 0xe0);
            *(int *)((char *)s1 + 0xe4) = e0;
            s1->charId = side_getMemberM01(e0) & 0xff;
            *(int *)((char *)s1 + 0x9c) = charRes_get(s1->charId);
            s1->flags498 &= 0xf7ffffff;
            s1->pendingAnimId = *(unsigned short *)((char *)s1 + 0xe8);
            actor_startPartnerAnim(s1);
        }
    }
    actor_runPreUpdate((char *)s1);
    a1 = s1->posX;
    *(short *)((char *)&g_sides[0].pad1d0[0x70] + idx * 0x248) = a1;
    r = actor_runPartnerStateChecks(s1, a1);
    if (r != -1) {
        m = side_getH12(s1->id);
        if ((m & 0x2020) != 0) {
            s1->queuedMoveId = r;
        } else {
            s1->pendingAnimId = r;
            actor_startPartnerAnim(s1);
        }
    }
    actor_updateFlagHandlers(s1);
}
