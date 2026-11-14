/* NON-MATCHING best attempt: best 99.5%: only idx register differs (ours a0 in the k in 7..14 switch tail and k<5 path, target s1 for the whole idx web). Tried int/unsigned short idx, temp t for the switch, ternary k, case order (2,6,3,7 gives target compare order), local copy of b->b1. Next: make idx a single web (e.g. merge via a shared variable / goto to common tail) */
#include "symbols.h"
#include "scene.h"

extern void FUN_0033ab40(void);
extern unsigned char FUN_0033a9b0(void *a, void *b, int c);
extern unsigned char actor_getSide(unsigned int id);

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

/* FUN_001802a0 0x1802A0, 928 bytes */
short FUN_001802a0(LA *a, LC *b)
{
    int idx;
    unsigned char k;
    int c;
    int t;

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
    idx = (s * 0x3C) & 0xFFFF;
    if (k >= 7 && k < 15) {
        if (k == 10 || k == 14) {
            switch ((a->w538 & 0xF0000) >> 16) {
            case 2:
            case 6:
                idx = (idx + 9) & 0xFFFF;
                break;
            case 3:
            case 7:
                idx = (idx + 12) & 0xFFFF;
                break;
            default:
                idx = (idx + 9) & 0xFFFF;
                break;
            }
            if (a->b4f0 & 0x80) {
                idx = (idx + 2) & 0xFFFF;
            } else if (a->b4f0 & 0x40) {
                idx = (idx + 1) & 0xFFFF;
            }
            return ((short *)g_9bb840)[idx & 0xFFFF];
        }
        if (k >= 11) {
            k = 5;
        } else {
            k = 2;
        }
    }
    if (k < 5) {
        FUN_0033ab40();
        c = FUN_0033a9b0(a, b, k) & 0xFF;
        if ((unsigned)(c - 3) < 2) {
            a->w530 = a->w530 | 0x10000;
            *(unsigned int *)((char *)&g_sides[0].flags0c + (actor_getSide(a->id) & 0xFF) * 0x248) |= 4;
            a->p518->w494 = a->p518->w494 | 0x400000;
        }
        idx = (idx + (((c - 1) * 15) & 0xFFFF)) & 0xFFFF;
        if (a->b4f0 & 0x80) {
            return ((short *)g_9bb840)[((idx & 0xFFFF) + 5) & 0xFFFF];
        }
        if (a->b4f0 & 0x40) {
            return ((short *)g_9bb840)[((idx & 0xFFFF) + 4) & 0xFFFF];
        }
        if (a->p518->w490 & 0x1000) {
            idx = (idx + 2) & 0xFFFF;
        }
        if (a->w48c & 8) {
            idx = (idx + 1) & 0xFFFF;
        }
        return ((short *)g_9bb840)[idx & 0xFFFF];
    }
    if ((FUN_0033a9b0(a, b, k) & 0xFF) == 6) {
        idx = (idx + 30) & 0xFFFF;
        a->w530 = a->w530 | 0x10000;
        *(unsigned int *)((char *)&g_sides[0].flags0c + (actor_getSide(a->id) & 0xFF) * 0x248) |= 4;
        a->p518->w494 = a->p518->w494 | 0x400000;
    }
    idx = (idx + 6) & 0xFFFF;
    if (a->b4f0 & 0x80) {
        idx = (idx + 2) & 0xFFFF;
    } else if (a->b4f0 & 0x40) {
        idx = (idx + 1) & 0xFFFF;
    }
    return ((short *)g_9bb840)[idx & 0xFFFF];
}
