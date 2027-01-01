#include "symbols.h"

typedef struct KO {
    char pad0[0x8c];
    unsigned char f8c;
    char pad1[0xec - 0x8d];
    unsigned short fec;
    char pad2[0x48c - 0xee];
    unsigned int f48c;
    char pad3[4];
    unsigned int f494;
    char pad4[4];
    unsigned int f49c;
    char pad5[0x518 - 0x4a0];
    int f518;
    int f51c;
    char pad6[0x530 - 0x520];
    unsigned int f530;
} KO;

extern unsigned char actor_isTaskRefStale(int v);
extern short actor_checkContactType2(KO *o);
extern short actor_checkContactType1(KO *o);
extern short actor_checkKoDizzyGuardCrush(KO *o);
extern void actor_stepBranchScript(KO *o, int a);
extern void actor_updateGauges(KO *o);

/* actor_checkInterrupts 0x181AC0, 528 bytes */
/* desc: Runs the branch, contact and KO/dizzy/guard-crush checks and returns the move id to switch to, or -1. */
short actor_checkInterrupts(KO *o)
{
    short r = -1;
    short t;
    if (actor_isTaskRefStale(o->f518)) o->f518 = 0;
    if (actor_isTaskRefStale(o->f51c)) o->f51c = 0;
    if (o->f530 & 0x40000) {
        if (o->f8c & 0x80) o->f8c = o->f8c & 0x7f;
        else o->f8c = o->f8c | 0x80;
        o->f530 &= ~0x40000;
    }
    if (o->f530 & 0x80000) {
        if (o->f8c & 2) o->f8c = o->f8c & 0xfd;
        else o->f8c = o->f8c | 2;
        o->f530 &= ~0x80000;
    }
    if (!(o->f494 & 0x8000000)) actor_stepBranchScript(o, 1);
    t = actor_checkContactType2(o);
    if (t != -1) {
        r = t;
        o->f49c &= ~0x40000000;
        if (g_settings.arcadeMode == 0) {
            if (o->f48c & 0x1000000) o->f49c |= 0x40000000;
            else if (o->f48c & 0x2000000) o->f49c |= 0x40000000;
            else if (o->fec == 0x125) o->f49c |= 0x40000000;
        }
    }
    t = actor_checkContactType1(o);
    if (t != -1) r = t;
    actor_updateGauges(o);
    t = actor_checkKoDizzyGuardCrush(o);
    if (t != -1) r = t;
    return r;
}
