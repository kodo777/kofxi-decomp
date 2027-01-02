#include "symbols.h"

extern void actor_resetContactState(char *p);
extern void actor_applyGuardStunFlags(char *p);
extern void actor_clearContactRequests(char *p);
extern void actor_markAttackContact(Actor *p);
extern int actor_guardHolds(unsigned a, char *p, unsigned char c);
extern short actor_applyAttackEntry(char *obj, int unused, int idx, unsigned short *out);
extern int actor_getGuardResult(char *p, int c);
extern void side_setContactClass(char *p);
extern void gfx_setMemberDepthRank(unsigned x, int a);
extern void actor_startPartnerAnim(char *p);
extern void bullet_startPendingAttackAnim(char *p);
extern void FUN_0014e3f0(int, char *);
extern void bullet_transferToSide(int a, int b, int c);

/* bullet_handleContact 0x163E80, 816 bytes */
/* desc: Processes a command-controlled bullet's pending contact requests, including transfer to the other side. */
void bullet_handleContact(Actor *p)
{
    unsigned short sp;
    short r;
    int k;
    char *s0;
    unsigned short v;

    sp = 0;
    if (p->dealtContactRequest == 1)
        side_setContactClass((char *)p);
    if (p->takenContactRequest == 1) {
        actor_resetContactState((char *)p);
        p->contactActor = p->takenContactSource;
        actor_applyGuardStunFlags((char *)p);
        p->hitsLeft -= 1;
        *(int *)&p->flags494 |= 1;
        *(int *)&p->contactResultBits |= 1;
        actor_clearContactRequests((char *)p);
        p->contactEffectBits = sp;
        return;
    }
    if (p->dealtContactRequest == 1) {
        actor_resetContactState((char *)p);
        p->contactActor = p->dealtContactTarget;
        gfx_setMemberDepthRank(p->id, 0);
        p->prevFrameFlags = 0;
        v = p->dealtContactKind & 0x7f;
        s0 = *(char **)((char *)p + 0x518);
        if (p->dealtContactAttackId >= 0x70) {
            p->linkedHitActor = p->dealtContactTarget;
            switch (actor_getGuardResult((char *)p, p->dealtContactKind)) {
            case 0:
                r = actor_applyAttackEntry((char *)p, 0, p->dealtContactAttackId - 0x70, &sp);
                if (r != -1) {
                    k = (sp & 0xc000) >> 14;
                    switch (k) {
                    case 0: {
                        unsigned id = p->id;
                        char *t = *(char **)((char *)g_sides[(id & 0xc) >> 2].memberPtr[(id & 0x30) >> 4] + 16);
                        *(short *)(t + 0xf0) = r;
                        actor_startPartnerAnim(t);
                        break;
                    }
                    case 1:
                        *(short *)&p->pendingAnimId = r;
                        bullet_startPendingAttackAnim((char *)p);
                        break;
                    case 2:
                        *(short *)&p->pendingAnimId = r;
                        bullet_startPendingAttackAnim((char *)p);
                        break;
                    case 3:
                        *(short *)&p->pendingAnimId = r;
                        actor_startExtraAnim((Actor *)(p));
                        break;
                    }
                }
                break;
            }
        } else {
            if (v >= 0x18 && v < 0x1c) {
                if (p->flipFlags & 2)
                    p->flipFlags &= 0xfd;
                else
                    p->flipFlags |= 2;
                if (p->originalOwnerId == 0) {
                    p->originalOwnerId = p->id & 0x3f;
                    p->originalOwnerId |= 0x8000;
                }
                if (*(unsigned char *)(s0 + 0x59c) & 2) {
                    FUN_0014e3f0(*(int *)(s0 + 0x5a4), s0);
                    *(unsigned char *)(s0 + 0x59c) &= 0xe7;
                }
                bullet_transferToSide(*(int *)&p->id, p->slot5e4, *(int *)(s0 + 0xdc));
                actor_markAttackContact((Actor *)p);
                *(int *)&p->flags494 |= 0x200000;
                actor_clearContactRequests((char *)p);
                return;
            }
        }
        p->hitsLeft -= 1;
        actor_markAttackContact((Actor *)p);
        if ((*(unsigned *)(s0 + 0xdc) & 0x8300) && (p->dealtContactKind < 15 || p->dealtContactKind >= 28)) {
            if (actor_guardHolds(*(unsigned *)&p->dealtContactTarget, (char *)p, p->dealtContactKind) == 0)
                *(int *)&p->flags494 |= 0x80000;
        } else
            *(int *)&p->flags494 |= 0x100000;
        actor_clearContactRequests((char *)p);
    }
}
