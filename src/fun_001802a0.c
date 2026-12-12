#include "symbols.h"
#include "scene.h"
extern unsigned char practice_forceCounterHitType(void *a, void *b, int c);
extern unsigned char actor_getOpponentSide(unsigned int id);

typedef struct LA {
    char pad0[0xdc];
    unsigned int id;
    char pad1[0x48c - 0xe0];
    unsigned int w48c;
    char pad2[0x4f0 - 0x490];
    unsigned char b4f0;
    char pad3[0x518 - 0x4f1];
    struct LB *p518;
    char pad4[0x530 - 0x51c];
    unsigned int w530;
    char pad5[0x538 - 0x534];
    unsigned int w538;
} LA;

typedef struct LB {
    char pad0[0x490];
    unsigned int w490;
    unsigned int w494;
} LB;

typedef struct LC {
    char pad0[1];
    unsigned char b1;
    char pad1[0xc - 2];
    unsigned char bc;
} LC;

/* actor_pickHitReactionMove 0x1802A0, 928 bytes */
/* desc: Picks the hit-reaction move from g_hitReactionTable: 0x3C entries per attack class, +15 per hit level (counter type from practice_forceCounterHitType), +5 KO, +4 dizzy, +2/+1 stance bits. */
short actor_pickHitReactionMove(LA *a, LC *b)
{
    unsigned short idx;
    unsigned char k;
    int c;

    unsigned char s;
    s = b->b1;
    a->w530 = a->w530 & 0xFFFEFFFF;
    if (s < 0x20) {
        return -1;
    }
    if (s >= 0x70) {
        return -1;
    }
    k = b->bc;
    idx = s * 0x3C;
    if (k >= 7 && k < 15) {
        if (k == 10 || k == 14) {
            switch ((a->w538 & 0xF0000) >> 16) {
            case 2:
            case 6:
                idx += 9;
                break;
            case 3:
            case 7:
                idx += 12;
                break;
            default:
                idx += 9;
                break;
            }
            if (a->b4f0 & 0x80) {
                idx += 2;
            } else if (a->b4f0 & 0x40) {
                idx += 1;
            }
            return ((short *)g_hitReactionTable)[idx];
        }
        if (k >= 11) {
            k = 5;
        } else {
            k = 2;
        }
    }
    if (k < 5) {
        practice_applyGuardOption();
        c = practice_forceCounterHitType(a, b, k) & 0xFF;
        if ((unsigned)(c - 3) < 2) {
            a->w530 = a->w530 | 0x10000;
            *(unsigned int *)((char *)&g_sides[0].flags0c + (actor_getOpponentSide(a->id) & 0xFF) * 0x248) |= 4;
            a->p518->w494 = a->p518->w494 | 0x400000;
        }
        idx += (unsigned short)((c - 1) * 15);
        if (a->b4f0 & 0x80) {
            return ((short *)g_hitReactionTable)[(unsigned short)(idx + 5)];
        }
        if (a->b4f0 & 0x40) {
            return ((short *)g_hitReactionTable)[(unsigned short)(idx + 4)];
        }
        if (a->p518->w490 & 0x1000) {
            idx += 2;
        }
        if (a->w48c & 8) {
            idx += 1;
        }
        return ((short *)g_hitReactionTable)[idx];
    }
    if ((practice_forceCounterHitType(a, b, k) & 0xFF) == 6) {
        idx += 30;
        a->w530 = a->w530 | 0x10000;
        *(unsigned int *)((char *)&g_sides[0].flags0c + (actor_getOpponentSide(a->id) & 0xFF) * 0x248) |= 4;
        a->p518->w494 = a->p518->w494 | 0x400000;
    }
    idx += 6;
    if (a->b4f0 & 0x80) {
        idx += 2;
    } else if (a->b4f0 & 0x40) {
        idx += 1;
    }
    return ((short *)g_hitReactionTable)[idx];
}
