#include "symbols.h"

typedef struct E180740 { int v; int pad[8]; } E180740;
extern E180740 g_9b4088[];
extern int actor_getOpponentSide(unsigned int a);
extern int *side_getOpponentPointTask(unsigned int a);
extern void actor_initDefaultContact(void *a);
extern short actor_getContactReactionMove(void *a, void *b);
extern short actor_pickHitReactionMove(void *a, void *b);
extern unsigned short pad_getSlotInput(int a, int b);
extern void actor_setFlag276Bit40(void *a, int b);
extern void FUN_0014e3f0(int a, void *b);

/* actor_checkKoDizzyGuardCrush 0x180740, 1120 bytes */
/* desc: Starts KO (+0x4F0 bit 0x80), dizzy (0x40; mash-out timer +0x582) or guard crush (0x20) and returns the move id to start, or -1. */
short actor_checkKoDizzyGuardCrush(Actor *a)
{
    short r = -1;
    int k = 0x10f;
    short t;
    short u;
    if ((a->koDizzyCrushBits & 0x80) && !(a->flags494 & 0x10000)) {
        if (g_settings.playStyle == 0) {
            short v = side_sumMemberHealth((unsigned char)((a->id & 0xc) >> 2));
            unsigned char w = *((unsigned char *)&g_sides[0].b05 + ((a->id & 0xc) >> 2) * 0x248);
            if (w + v == 0) {
                g_1d4d918 |= 0x80;
            }
        } else {
            g_1d4d918 |= 0x80;
        }
        if (*(int *)((char *)a + 0x528) == 0) {
            actor_initDefaultContact(a);
        }
        g_9b4088[actor_getOpponentSide(a->id) & 0xff].v = k;
        FUN_0015c870(0x106, side_getOpponentPointTask(a->id), 0, k);
        FUN_0014e3f0(0x2ff, a);
        a->flags494 |= 0x10000;
        if (a->flags494 & 0xc00) {
            if (a->posY >= 672) {
                if (a->state & 0x1c) {
                    u = 0x12e;
                    a->branchMoveId = u;
                } else {
                    u = 0x12d;
                    a->branchMoveId = u;
                }
                return u;
            }
        }
        if (*(unsigned char *)((char *)a + 0x521) >= 111) {
            if (a->branchMoveId < 304) {
                r = 0x142;
                a->branchMoveId = r;
            }
            return r;
        }
        t = actor_getContactReactionMove(a, (char *)a + 0x520);
        a->branchMoveId = t;
        return t;
    }
    if ((a->koDizzyCrushBits & 0x40) && !(a->flags494 & 0x100)) {
        if (*(int *)((char *)a + 0x528) == 0) {
            actor_initDefaultContact(a);
        }
        {
            short *p = (short *)((char *)&g_sides[0].member[0].stunGauge + ((a->id & 0xc) >> 2) * 0x248);
            *(short *)((char *)p + (((a->id & 0x30) >> 4) << 5)) = 0x70;
        }
        *(short *)&a->gaugeLockTimer = 0xf0;
        *(short *)((char *)a + 0x4bc) = 0;
        a->flags494 |= 0x100;
        t = actor_pickHitReactionMove(a, (char *)a + 0x520);
        a->branchMoveId = t;
        *(short *)&a->dizzyTimer = 300;
        a->hitCheckTimer = 600;
        return t;
    }
    if ((a->flags494 & 0x180) == 0x180) {
        if (pad_getSlotInput(actor_getPadSlot(a->id), 2) & 0xffff) {
            actor_setFlag276Bit40((char *)a + 0x268, 1);
            *(short *)&a->dizzyTimer -= 4;
        }
        if (g_1d4d918 & 0x10100) {
            *(short *)&a->dizzyTimer = 0;
        }
        if ((*(short *)&a->dizzyTimer)-- < 0) {
            *(short *)&a->dizzyTimer = -1;
            a->koDizzyCrushBits &= 0xbf;
            a->flags494 &= ~0x100;
            a->flags494 &= ~0x80;
            return 0;
        }
    }
    if ((a->koDizzyCrushBits & 0x20) && !(a->flags494 & 0x20)) {
        g_sides[(a->id & 0xc) >> 2].flags0c |= 1;
        g_sides[(a->id & 0xc) >> 2].member[(a->id & 0x30) >> 4].guardGauge = 0x70;
        *(short *)((char *)a + 0x4c4) = 0;
        if (a->posY >= 672) {
            t = 0x124;
            a->flags494 |= 0x20;
        } else {
            t = 0x142;
        }
        a->branchMoveId = t;
        a->koDizzyCrushBits &= 0xdf;
        FUN_0015c870(0x101, side_getMemberTask(a->id), *(short *)((char *)a + 0x37c), *(short *)((char *)a + 0x37e), *(unsigned char *)((char *)a + 0x381), 1);
        return t;
    }
    return -1;
}
