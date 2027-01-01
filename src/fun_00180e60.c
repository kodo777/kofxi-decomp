#include "symbols.h"

extern void actor_clearColorEffect(void *p);
extern void actor_resetMoveState(void *p);
extern short actor_applyHitEntry(void *a, int b, unsigned char c, unsigned short *out);
extern short actor_applyAttackEntry(void *a, int b, int c, unsigned short *out);
extern void actor_type2HitStub(void *p);
extern void actor_handleChar26Contact(void *p, int f);
extern void actor_applyContactStateOverride(void *p, int a, int b);
extern void actor_clearContactRequests(void *p);
extern void actor_recordLinkedPair(void *p, int a);
extern void side_recordHitBonus(void *p, int a);
extern void gfx_setMemberDepthRank(unsigned a, int b);
extern void side_setContactClass(char *p);
extern void actor_resetContactState(void *p);
extern void actor_markType2Contact(void *p);

/* actor_checkContactType2 0x180E60, 640 bytes */
/* desc: Handles contact requests of type 2 and returns the animation to start, or -1. */
short actor_checkContactType2(char *p)
{
    unsigned short sp = 0;
    if (*(unsigned char *)(p + 0x36c) == 2) {
        short r;
        char *o = *(char **)(p + 0x374);
        int c;
        *(unsigned int *)(p + 0x498) &= ~0xc00;
        actor_clearColorEffect(p);
        c = *(unsigned char *)(p + 0xf7);
        actor_resetMoveState(p);
        *(unsigned short *)(p + 0xf2) = 0xffff;
        *(unsigned int *)(p + 0x270) &= 0xffedb7ff;
        *(char **)(p + 0x518) = o;
        *(char **)(p + 0x51c) = o;
        if (*(unsigned short *)(p + 0x3a4) & 0x200) {
            *(unsigned short *)(p + 0x3a4) |= 0x100;
        }
        r = actor_applyHitEntry(*(void **)(p + 0x51c), 1, *(unsigned char *)(p + 0x36d), &sp);
        if (!(sp & 0x200)) {
            if (*(unsigned char *)(p + 0x36e) & 0x40)
                *(unsigned char *)(p + 0x8c) &= 0xfd;
            else
                *(unsigned char *)(p + 0x8c) |= 2;
        }
        *(unsigned int *)(p + 0x530) &= 0xffefffff;
        if (*(unsigned char *)(p + 0x36d) == 1)
            *(unsigned int *)(p + 0x530) |= 0x100000;
        *(short *)(p + 0x50c) = r;
        if (r != -1) {
            actor_type2HitStub(p);
            actor_handleChar26Contact(p, c);
        }
        *(unsigned int *)(p + 0x530) |= 1;
        *(unsigned char *)(p + 0x57e) = 0;
        *(unsigned char *)(p + 0x57d) = 0;
        actor_applyContactStateOverride(p, *(unsigned char *)(p + 0x57d), 0);
        actor_clearContactRequests(p);
        *(unsigned short *)(p + 0x534) = sp & ~0x40;
        actor_recordLinkedPair(p, *(unsigned short *)(p + 0x534));
        side_recordHitBonus(o, 1);
        gfx_setMemberDepthRank(*(unsigned int *)(p + 0xdc), 1);
        *(unsigned char *)(p + 0x28a) = 0;
        return r;
    }
    if (*(unsigned char *)(p + 0x35c) == 2) {
        char *o = *(char **)(p + 0x364);
        short r;
        if (!(*(unsigned int *)(o + 0xdc) & 0x300)) {
            actor_clearContactRequests(p);
            return -1;
        }
        side_setContactClass(p);
        actor_resetContactState(p);
        *(char **)(p + 0x518) = o;
        *(char **)(p + 0x51c) = o;
        gfx_setMemberDepthRank(*(unsigned int *)(p + 0xdc), 0);
        *(unsigned char *)(p + 0x28a) = 0;
        r = actor_applyAttackEntry(p, 1, *(unsigned char *)(p + 0x368), &sp);
        if (r != -1) {
            actor_markType2Contact(p);
            actor_retargetCmdSlots(p, (unsigned short)r);
        }
        *(unsigned char *)(p + 0x57e) = 0;
        *(unsigned char *)(p + 0x57d) = 0;
        actor_applyContactStateOverride(p, *(unsigned char *)(p + 0x57d), 0);
        actor_clearContactRequests(p);
        return r;
    }
    return -1;
}
