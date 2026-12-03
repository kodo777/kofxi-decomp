#include "symbols.h"

extern void *side_getMemberActor(int a);
extern int actor_isAnimEnd(void *p);
extern int actor_pickPartnerAnim(void *p);
extern void actor_startPartnerAnim(void *p);
extern void actor_updateFlagHandlers(void *p);

/* actor_runMemberState10 0x186810, 304 bytes */
/* desc: Handler for member state 10 in g_tbl_363bc0: clears flag bits at 0x8c under certain conditions, then picks a partner
 * animation. */
void actor_runMemberState10(void *arg0)
{
    char *s0;
    short r;
    unsigned short st;

    s0 = (char *)side_getMemberActor(*(int *)(*(char **)((char *)arg0 + 0x10) + 0xdc));
    actor_runPreUpdate(s0);
    st = *(unsigned short *)(s0 + 0xec);
    if (st == 0x54) {
        if (actor_isAnimEnd(s0 + 0x268)) {
            *(unsigned char *)(s0 + 0x8c) &= 0xc3;
            *(unsigned char *)(s0 + 0xf6) = 2;
        }
    } else if (st == 0) {
        *(unsigned char *)(s0 + 0x8c) &= 0xc3;
        *(unsigned char *)(s0 + 0xf6) = 2;
    } else if (st == 5) {
        *(unsigned char *)(s0 + 0x8c) &= 0xc3;
        *(unsigned char *)(s0 + 0xf6) = 2;
    } else if (*(int *)(s0 + 0x494) & 0x200) {
        *(unsigned char *)(s0 + 0x8c) &= 0xc3;
        *(unsigned char *)(s0 + 0xf6) = 2;
    } else if (*(int *)(s0 + 0x490) & 2) {
        *(unsigned char *)(s0 + 0x8c) &= 0xc3;
        *(unsigned char *)(s0 + 0xf6) = 2;
    }
    r = actor_pickPartnerAnim(s0);
    if (r != -1) {
        *(short *)(s0 + 0xf0) = r;
        actor_startPartnerAnim(s0);
    }
    actor_updateFlagHandlers(s0);
}
