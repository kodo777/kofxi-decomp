#include "symbols.h"

typedef struct O1810 O1810;
struct O1810 {
    char pad000[0x8c];
    unsigned char f8c;
    char pad08d[0xdc - 0x8d];
    unsigned int fdc;
    char pad0e0[0xf2 - 0xe0];
    unsigned short ff2;
    char pad0f4[0xf7 - 0xf4];
    unsigned char ff7;
    char pad0f8[0x270 - 0xf8];
    unsigned int f270;
    char pad274[0x27e - 0x274];
    unsigned char f27e;
    unsigned char f27f;
    char pad280[0x287 - 0x280];
    unsigned char f287;
    char pad288[0x28a - 0x288];
    unsigned char f28a;
    char pad28b;
    short f28c[1];
    char pad28e[0x35c - 0x28e];
    unsigned char f35c;
    unsigned char f35d;
    char pad35e[2];
    int f360;
    O1810 *f364;
    unsigned char f368;
    char pad369[3];
    unsigned char f36c;
    unsigned char f36d;
    unsigned char f36e;
    char pad36f;
    int f370;
    O1810 *f374;
    unsigned char f378;
    char pad379[0x37c - 0x379];
    short f37c;
    short f37e;
    char pad380;
    unsigned char f381;
    char pad382[0x39a - 0x382];
    short f39a;
    char pad39c[0x494 - 0x39c];
    unsigned int f494;
    unsigned int f498;
    unsigned int f49c;
    char pad4a0[0x4eb - 0x4a0];
    unsigned char f4eb;
    char pad4ec[0x50c - 0x4ec];
    short f50c;
    char pad50e[0x518 - 0x50e];
    O1810 *f518;
    O1810 *f51c;
    char f520[0x530 - 0x520];
    unsigned int f530;
    unsigned short f534;
    char pad536[0x57d - 0x536];
    signed char f57d;
    unsigned char f57e;
    char pad57f[0x5dc - 0x57f];
    int *f5dc;
    char pad5e0[0x5f8 - 0x5e0];
    short f5f8[1];
};

extern void side_setContactClass(O1810 *p);
extern void actor_clearColorEffect(O1810 *p);
extern void mem_copy(void *d, void *s, int n);
extern void actor_resetMoveState(O1810 *p);
extern char *side_getPointActor(unsigned int id);
extern unsigned char actor_getGuardResult(O1810 *p, unsigned char k);
extern short actor_applyHitEntry(O1810 *a, unsigned char b, unsigned char c, unsigned short *out);
extern short actor_applyAttackEntry(O1810 *a, int b, unsigned char c, unsigned short *out);
extern signed char actor_lookupHitStopValue(O1810 *p, int a, int b);
extern short actor_getContactReactionMove(O1810 *a, void *b);
extern void actor_updateTurnFlag(O1810 *p);
extern int actor_needsTurnAround(O1810 *p);
extern void actor_applyGuardStunFlags(O1810 *p);
extern void actor_clearContactRequests(O1810 *p);
extern void actor_markAttackContact(Actor *p);
extern void actor_queueContactDamage(O1810 *p, int a);
extern void actor_applyContactStateOverride(O1810 *p, unsigned char a, unsigned char b);
extern void actor_recordLinkedPair(O1810 *p, unsigned short a);
extern int *side_getOpponentPointTask(unsigned int a);
extern void actor_handleChar26Contact(O1810 *p, unsigned char flag);
extern void side_recordHitBonus(O1810 *p, int flag);
extern void gfx_setMemberDepthRank(unsigned int x, int a);
extern void array_setS16(short *arr, int idx, int val);
extern void actor_startShake(short *p, int mode);
extern int actor_guardHolds(O1810 *a, O1810 *p, unsigned char c);

/* actor_checkContactType1 0x1810E0, 2368 bytes */
/* desc: Handles contact requests of type 1 and returns the animation to start, or -1. */
short actor_checkContactType1(O1810 *o)
{
    short r = -1;
    unsigned short flags = 0;
    unsigned char tbl[8] = { 0, 1, 2, 0, 0, 1, 2, 0 };
    int n;
    O1810 *s;
    unsigned char k;
    unsigned char c;
    int *v;

    o->f4eb = 0;
    if (o->f35c == 1)
        side_setContactClass(o);
    if (o->f36c == 1) {
        s = o->f374;
        o->f498 &= ~0xc00;
        actor_clearColorEffect(o);
        k = o->ff7;
        o->f36d &= 0x7f;
        mem_copy(o->f520, &o->f36c, 16);
        o->f518 = s;
        if (o->f36e & 0x20)
            o->f4eb = 1;
        if (o->f36d != 0x6f) {
            actor_resetMoveState(o);
            o->ff2 = 0xffff;
            o->f270 &= 0xffedb7ff;
        }
        switch (o->f36e & 3) {
        case 0:
            o->f530 &= ~0xc0;
            o->f8c &= 0x7f;
            break;
        case 1:
            o->f530 |= 0x40;
            break;
        case 2:
            o->f530 |= 0x80;
            break;
        case 3:
            o->f8c |= 0x80;
            break;
        }
        if (o->f36d != 0x6f) {
            if (o->f36e & 4)
                o->f530 |= 0x100;
            c = o->f8c;
            if ((unsigned char)(c & 2) == (unsigned char)(s->f8c & 2)) {
                if (c & 0x80)
                    o->f8c = c & 0x7f;
                else
                    o->f8c = c | 0x80;
            }
            o->f57e = 1;
        }
        if (s->f287 & 1)
            o->f49c |= 0x20000000;
        else
            o->f49c &= ~0x20000000;
        if (o->f36d >= 0x70) {
            side_getPointActor(o->fdc);
            if (o->f35c == 1 && o->f360 == o->f370) {
                o->f36d = 0x30;
                mem_copy(o->f520, &o->f36c, 16);
                actor_clearLinkedPairs();
            }
        }
        if (o->f36d >= 0x70) {
            o->f51c = s;
            switch (actor_getGuardResult((O1810 *)s, o->f378)) {
            case 0:
                r = actor_applyHitEntry(o->f51c, 0, o->f36d - 0x70, &flags);
                if (!(flags & 0x200)) {
                    if (o->f8c & 0x80)
                        o->f8c &= 0x7f;
                    if (o->f36e & 0x40)
                        o->f8c &= 0xfd;
                    else
                        o->f8c |= 2;
                }
                o->f50c = r;
                break;
            case 1:
            case 2:
                o->f530 |= 0x400;
                break;
            case 3:
                o->f530 |= 0x800;
                break;
            }
            o->f57d = actor_lookupHitStopValue(o, 0, 0);
            o->f39a += 2;
        } else if (o->f36d == 0x6f) {
            r = -1;
            o->f530 |= 0x1000;
            o->f57d = 0;
        } else {
            r = o->f50c = actor_getContactReactionMove(o, &o->f36c);
            o->f57d = actor_lookupHitStopValue(o, 0, 1);
        }
        if (o->f530 & 0x400) {
            actor_updateTurnFlag(o);
            if (actor_needsTurnAround(o)) {
                if (o->f8c & 0x80)
                    o->f8c = o->f8c & 0x7f;
                else
                    o->f8c = o->f8c | 0x80;
            }
            actor_applyGuardStunFlags(o);
            actor_queueContactDamage(o, 1);
            o->f57e = 1;
            o->f57d = actor_lookupHitStopValue(o, 0, 2);
            actor_applyContactStateOverride(o, o->f57d, 0);
            actor_clearContactRequests(o);
            o->f534 = 0;
            actor_recordLinkedPair(o, o->f534);
            if (!(o->f36e & 0x10))
                fx_runCommand(0x101, side_getMemberTask(o->fdc), o->f37c, o->f37e, o->f381, 0);
            return r;
        }
        if (o->f530 & 0x800) {
            o->f8c &= 0x7f;
            actor_applyGuardStunFlags(o);
            actor_queueContactDamage(o, 2);
            o->f57e = 0;
            o->f57d = actor_lookupHitStopValue(o, 0, 0);
            actor_applyContactStateOverride(o, o->f57d, 0);
            actor_clearContactRequests(o);
            if (!(o->f36e & 0x10)) {
                if (s->f5dc)
                    v = s->f5dc;
                else
                    v = side_getOpponentPointTask(o->fdc);
                fx_runCommand(0x101, v, o->f37c, o->f37e, o->f381, 0);
            }
        } else {
            if (r != -1) {
                actor_applyGuardStunFlags(o);
                actor_handleChar26Contact(o, k);
                g_sides[(s->fdc & 0xc) >> 2].b07++;
            }
            side_recordHitBonus(s, 0);
            gfx_setMemberDepthRank(o->fdc, 1);
            o->f28a = 0;
            if (o->f530 & 0x1000) {
                actor_queueContactDamage(o, 0);
                o->f57d = 0;
                actor_applyContactStateOverride(o, o->f57d, 0);
                actor_clearContactRequests(o);
                k = (s->f27f & 0xf0) >> 4;
                n = k;
                if (n) {
                    array_setS16(o->f28c, 1, ((s->f27f & 0xf0) >> 4) + 1);
                    fx_runCommand(0x102, side_getMemberTask(o->fdc), n);
                } else {
                    array_setS16(o->f28c, 1, 0);
                }
            } else {
            actor_queueContactDamage(o, 0);
            actor_applyContactStateOverride(o, o->f57d, flags);
            actor_clearContactRequests(o);
            k = (s->f27f & 0xf0) >> 4;
            if (o->f57d)
                o->f534 = flags;
            else
                o->f534 = flags & ~0x40;
            actor_recordLinkedPair(o, o->f534);
            if (!(o->f36e & 8)) {
                if (s->f5dc)
                    v = s->f5dc;
                else
                    v = side_getOpponentPointTask(o->fdc);
                fx_runCommand(0x100, v, o->f37c, o->f37e, o->f381, (s->f27e & 0x70) >> 4, k);
            }
            n = k;
            if (n) {
                array_setS16(o->f28c, 1, ((s->f27f & 0xf0) >> 4) + 1);
                fx_runCommand(0x102, side_getMemberTask(o->fdc), n);
            } else {
                array_setS16(o->f28c, 1, 0);
            }
            if (o->f57d)
                actor_startShake(o->f5f8, tbl[o->f381]);
            }
            return r;
        }
    }
    if (o->f35c == 1) {
    s = o->f364;
    if (!(s->fdc & 0x300)) {
        actor_clearContactRequests(o);
        return -1;
    }
    if (o->f287 & 2)
        o->f49c &= ~0x10000000;
    else
        o->f49c |= 0x10000000;
    o->f270 &= ~0x600;
    o->f518 = s;
    gfx_setMemberDepthRank(o->fdc, 0);
    o->f28a = 0;
    o->f57e = 0;
    o->f368 &= 0x7f;
    if (o->f368 != 0x6f) {
        if (o->f368 >= 0x70) {
            o->f51c = o->f364;
            switch (actor_getGuardResult(o, o->f35d)) {
            case 0:
                r = actor_applyAttackEntry(o, 0, o->f368 - 0x70, &flags);
                break;
            }
        }
        actor_markAttackContact((Actor *)o);
        if (!actor_guardHolds(o->f364, o, o->f35d)) {
            o->f494 |= 0x80000;
            if (o->f368 >= 0x70)
                o->f39a++;
        }
        o->f57d = actor_lookupHitStopValue(o, 1, 0);
        actor_applyContactStateOverride(o, o->f57d, 0);
    }
    actor_clearContactRequests(o);
    return r;
    }
    return -1;
}
