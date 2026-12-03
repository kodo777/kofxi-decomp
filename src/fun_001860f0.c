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
    char *s1;
    short a1;
    short r;

    a0 = *(int *)(*(char **)((char *)arg0 + 0x10) + 0xdc);
    idx = (a0 & 0xc) >> 2;
    s1 = *(char **)((char *)side_getMemberTask(a0) + 0x10);
    if (*(int *)(s1 + 0x498) & 0x08000000) {
        if (*(unsigned short *)(s1 + 0xec) == 0) {
            e0 = *(int *)(s1 + 0xe0);
            *(int *)(s1 + 0xe4) = e0;
            *(unsigned short *)(s1 + 0xea) = side_getMemberM01(e0) & 0xff;
            *(int *)(s1 + 0x9c) = charRes_get(*(unsigned short *)(s1 + 0xea));
            *(int *)(s1 + 0x498) &= 0xf7ffffff;
            *(unsigned short *)(s1 + 0xf0) = *(unsigned short *)(s1 + 0xe8);
            actor_startPartnerAnim(s1);
        }
    }
    actor_runPreUpdate(s1);
    a1 = *(short *)s1;
    *(short *)((char *)&g_sides[0].pad1d0[0x70] + idx * 0x248) = a1;
    r = actor_runPartnerStateChecks(s1, a1);
    if (r != -1) {
        m = side_getH12(*(int *)(s1 + 0xdc));
        if ((m & 0x2020) != 0) {
            *(short *)(s1 + 0xf4) = r;
        } else {
            *(unsigned short *)(s1 + 0xf0) = r;
            actor_startPartnerAnim(s1);
        }
    }
    actor_updateFlagHandlers(s1);
}
