/* NON-MATCHING best attempt: best 92.2%: 688 vs 664 bytes. Saved-reg order differs (s5/s4 arg moves, s2/s3 base pointers swap), case 2 loop uses a0/a3 copy in the original but s2 directly in ours; switch order 1,2,3,4,-1 matches the compare chain. Slot struct stride 0x22E at 0x9B48C0. */
#include "symbols.h"

typedef struct Slot {
    unsigned short pad[13];
    unsigned short f1a;
    unsigned short tab[128];
    unsigned short f11c;
    unsigned short tab2[128];
    unsigned short f21e;
    unsigned short pad220[2];
    unsigned short f224[4];
    unsigned short pad22c;
} Slot;

extern Slot D_9B48C0[];
extern void FUN_001717c0(int);
extern void FUN_00171ad0(int);

/* FUN_00171810 0x171810, 672 bytes */
void FUN_00171810(int a, int mode)
{
    Slot *s = &D_9B48C0[a];
    unsigned short *p3 = s->tab2;
    unsigned short *p2 = s->tab;
    unsigned short *r = s->f224;
    unsigned short *q;
    int i;
    unsigned short x, y;

    FUN_001717c0(a * 0x1f);
    switch (mode) {
    case 1:
        FUN_00171ad0(a);
        return;
    case 2:
        q = p2;
        x = s->tab[s->f1a * 2];
        y = s->tab[s->f1a * 2 + 1];
        i = 0;
        do {
            q[0] = 0; i += 8; q[1] = 0; q[2] = 0; q[3] = 0;
            q[4] = 0; q[5] = 0; q[6] = 0; q[7] = 0;
            q[8] = 0; q[9] = 0; q[10] = 0; q[11] = 0;
            q[12] = 0; q[13] = 0; q[14] = 0; q[15] = 0;
            q += 16;
        } while (i < 64);
        s->f1a = 1;
        s->tab[0] = 0x8000;
        s->tab[1] = 0xffff;
        s->tab[2] = x;
        s->tab[3] = y;
        return;
    case 3:
        s->f21e = 0;
        s->f11c = 0;
        i = 0;
        do {
            p3[0] = 0; i += 8; p3[1] = 0; p3[2] = 0; p3[3] = 0;
            p3[4] = 0; p3[5] = 0; p3[6] = 0; p3[7] = 0;
            p3[8] = 0; p3[9] = 0; p3[10] = 0; p3[11] = 0;
            p3[12] = 0; p3[13] = 0; p3[14] = 0; p3[15] = 0;
            p3 += 16;
        } while (i < 64);
        return;
    case 4:
        s->f21e = 0;
        return;
    case -1:
        return;
    default:
        FUN_00171ad0(a);
        s->f1a = 0;
        i = 0;
        do {
            p2[0] = 0; i += 8; p2[1] = 0; p2[2] = 0; p2[3] = 0;
            p2[4] = 0; p2[5] = 0; p2[6] = 0; p2[7] = 0;
            p2[8] = 0; p2[9] = 0; p2[10] = 0; p2[11] = 0;
            p2[12] = 0; p2[13] = 0; p2[14] = 0; p2[15] = 0;
            p2 += 16;
        } while (i < 64);
        s->f11c = 0;
        i = 0;
        do {
            p3[0] = 0; i += 8; p3[1] = 0; p3[2] = 0; p3[3] = 0;
            p3[4] = 0; p3[5] = 0; p3[6] = 0; p3[7] = 0;
            p3[8] = 0; p3[9] = 0; p3[10] = 0; p3[11] = 0;
            p3[12] = 0; p3[13] = 0; p3[14] = 0; p3[15] = 0;
            p3 += 16;
        } while (i < 64);
        s->f21e = 0;
        r[0] = 0x100; r[1] = 0x200; r[2] = 0x400; r[3] = 0x800;
        return;
    }
}
