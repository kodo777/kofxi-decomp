#include "symbols.h"

extern void actor_resetContactState(char *p);
extern void actor_applyActivationFlags(char *p);
extern void actor_clearContactRequests(char *p);
extern void actor_markAttackContact(Actor *p);
extern int actor_isActivationUsable(unsigned a, char *p, unsigned char c);
extern short actor_applyAttackEntry(char *obj, int unused, int idx, unsigned short *out);
extern void actor_startPartnerAnim(char *p);
extern void bullet_startPendingAttackAnim(char *p);

/* actor_partnerHandleContact 0x163630, 448 bytes */
/* desc: Processes a partner actor's pending contact requests, starting the resulting animations or effects. */
void actor_partnerHandleContact(char *p)
{
    unsigned short sp;
    short r;
    int k;

    sp = 0;
    if (*(unsigned char *)(p + 0x36c) == 1) {
        actor_resetContactState(p);
        *(int *)(p + 0x518) = *(int *)(p + 0x374);
        actor_applyActivationFlags(p);
        *(int *)(p + 0x494) |= 1;
        *(int *)(p + 0x530) |= 1;
        actor_clearContactRequests(p);
        *(unsigned short *)(p + 0x534) = sp;
        return;
    }
    if (*(unsigned char *)(p + 0x35c) == 1) {
        actor_resetContactState(p);
        *(int *)(p + 0x518) = *(int *)(p + 0x364);
        if (*(unsigned char *)(p + 0x368) >= 0x70) {
            *(int *)(p + 0x51c) = *(int *)(p + 0x364);
            r = actor_applyAttackEntry(p, 0, *(unsigned char *)(p + 0x368) - 0x70, &sp);
            k = (sp & 0xc000) >> 14;
            switch (k) {
            case 0: {
                unsigned id = *(unsigned *)(p + 0xdc);
                char *t = *(char **)((char *)g_sides[(id & 0xc) >> 2].memberPtr[(id & 0x30) >> 4] + 16);
                *(short *)(t + 0xf0) = r;
                actor_startPartnerAnim(t);
                break;
            }
            case 1:
                *(short *)(p + 0xf0) = r;
                bullet_startPendingAttackAnim(p);
                break;
            case 2:
                *(short *)(p + 0xf0) = r;
                bullet_startPendingAttackAnim(p);
                break;
            case 3:
                *(short *)(p + 0xf0) = r;
                actor_startExtraAnim((Actor *)(p));
                break;
            }
        }
        actor_markAttackContact((Actor *)p);
        if (actor_isActivationUsable(*(unsigned *)(p + 0x364), p, *(char *)(p + 0x35d)) == 0)
            *(int *)(p + 0x494) |= 0x80000;
        actor_clearContactRequests(p);
    }
}
