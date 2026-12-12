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
short actor_checkKoDizzyGuardCrush(char *a)
{
    short r = -1;
    int k = 0x10f;
    short t;
    short u;
    if ((*(unsigned char *)(a + 0x4f0) & 0x80) && !(*(unsigned int *)(a + 0x494) & 0x10000)) {
        if (g_settings.playStyle == 0) {
            short v = side_sumMemberHealth((unsigned char)((*(unsigned int *)(a + 0xdc) & 0xc) >> 2));
            unsigned char w = *((unsigned char *)&g_sides[0].b05 + ((*(unsigned int *)(a + 0xdc) & 0xc) >> 2) * 0x248);
            if (w + v == 0) {
                g_1d4d918 |= 0x80;
            }
        } else {
            g_1d4d918 |= 0x80;
        }
        if (*(int *)(a + 0x528) == 0) {
            actor_initDefaultContact(a);
        }
        g_9b4088[actor_getOpponentSide(*(unsigned int *)(a + 0xdc)) & 0xff].v = k;
        FUN_0015c870(0x106, side_getOpponentPointTask(*(unsigned int *)(a + 0xdc)), 0, k);
        FUN_0014e3f0(0x2ff, a);
        *(unsigned int *)(a + 0x494) |= 0x10000;
        if (*(unsigned int *)(a + 0x494) & 0xc00) {
            if (*(short *)(a + 2) >= 672) {
                if (*(unsigned int *)(a + 0x48c) & 0x1c) {
                    u = 0x12e;
                    *(short *)(a + 0x50c) = u;
                } else {
                    u = 0x12d;
                    *(short *)(a + 0x50c) = u;
                }
                return u;
            }
        }
        if (*(unsigned char *)(a + 0x521) >= 111) {
            if (*(short *)(a + 0x50c) < 304) {
                r = 0x142;
                *(short *)(a + 0x50c) = r;
            }
            return r;
        }
        t = actor_getContactReactionMove(a, a + 0x520);
        *(short *)(a + 0x50c) = t;
        return t;
    }
    if ((*(unsigned char *)(a + 0x4f0) & 0x40) && !(*(unsigned int *)(a + 0x494) & 0x100)) {
        if (*(int *)(a + 0x528) == 0) {
            actor_initDefaultContact(a);
        }
        {
            short *p = (short *)((char *)&g_sides[0].member[0].stunGauge + ((*(unsigned int *)(a + 0xdc) & 0xc) >> 2) * 0x248);
            *(short *)((char *)p + (((*(unsigned int *)(a + 0xdc) & 0x30) >> 4) << 5)) = 0x70;
        }
        *(short *)(a + 0x4ba) = 0xf0;
        *(short *)(a + 0x4bc) = 0;
        *(unsigned int *)(a + 0x494) |= 0x100;
        t = actor_pickHitReactionMove(a, a + 0x520);
        *(short *)(a + 0x50c) = t;
        *(short *)(a + 0x582) = 300;
        *(short *)(a + 0x39a) = 600;
        return t;
    }
    if ((*(unsigned int *)(a + 0x494) & 0x180) == 0x180) {
        if (pad_getSlotInput(actor_getPadSlot(*(unsigned int *)(a + 0xdc)), 2) & 0xffff) {
            actor_setFlag276Bit40(a + 0x268, 1);
            *(short *)(a + 0x582) -= 4;
        }
        if (g_1d4d918 & 0x10100) {
            *(short *)(a + 0x582) = 0;
        }
        if ((*(short *)(a + 0x582))-- < 0) {
            *(short *)(a + 0x582) = -1;
            *(unsigned char *)(a + 0x4f0) &= 0xbf;
            *(unsigned int *)(a + 0x494) &= ~0x100;
            *(unsigned int *)(a + 0x494) &= ~0x80;
            return 0;
        }
    }
    if ((*(unsigned char *)(a + 0x4f0) & 0x20) && !(*(unsigned int *)(a + 0x494) & 0x20)) {
        g_sides[(*(unsigned int *)(a + 0xdc) & 0xc) >> 2].flags0c |= 1;
        g_sides[(*(unsigned int *)(a + 0xdc) & 0xc) >> 2].member[(*(unsigned int *)(a + 0xdc) & 0x30) >> 4].guardGauge = 0x70;
        *(short *)(a + 0x4c4) = 0;
        if (*(short *)(a + 2) >= 672) {
            t = 0x124;
            *(unsigned int *)(a + 0x494) |= 0x20;
        } else {
            t = 0x142;
        }
        *(short *)(a + 0x50c) = t;
        *(unsigned char *)(a + 0x4f0) &= 0xdf;
        FUN_0015c870(0x101, side_getMemberTask(*(unsigned int *)(a + 0xdc)), *(short *)(a + 0x37c), *(short *)(a + 0x37e), *(unsigned char *)(a + 0x381), 1);
        return t;
    }
    return -1;
}
