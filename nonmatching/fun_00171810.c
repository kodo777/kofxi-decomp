/* NON-MATCHING best attempt: best 96.9%: case 2 now matches except operand order: 'SlotPair *q = s->tab;' block-local pointer loop (q->x=0;q->y=0;q++) gives the 'move a0,s2' copy + a3 counter, and x/y loads + stores via s->tab[..] give s1 offsets. Left: prologue a0/a1->s5/s4 moves scheduled late, s2(tab)/s3(tab2) init order swapped (p2 decl before p3 makes it worse: 95.3%, swaps every loop reg), x load 'addu v1,s1,v1' vs ours 'addu v1,v1,s1'. Tried no-op: inline clearTab(p2), p2[i] loop, s->tab[i] loop (copy from s base, 94.6%). Untried: (s->tab + s->f1a)->x or idx local for operand order; mode copy into a local for the prologue. */
#include "symbols.h"

typedef struct SlotPair {
    unsigned short x;
    unsigned short y;
} SlotPair;

typedef struct Slot {
    unsigned short pad[13];
    unsigned short f1a;
    SlotPair tab[64];
    unsigned short f11c;
    SlotPair tab2[64];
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
    SlotPair *p3 = s->tab2;
    SlotPair *p2 = s->tab;
    unsigned short *r = s->f224;
    int i;
    unsigned short x, y;

    FUN_001717c0(a * 0x1f);
    switch (mode) {
    case 1:
        FUN_00171ad0(a);
        break;
    case 2:
        x = s->tab[s->f1a].x;
        y = s->tab[s->f1a].y;
        {
            SlotPair *q = s->tab;
            for (i = 0; i < 64; i++) {
                q->x = 0;
                q->y = 0;
                q++;
            }
        }
        s->f1a = 1;
        s->tab[0].x = 0x8000;
        s->tab[0].y = 0xffff;
        s->tab[1].x = x;
        s->tab[1].y = y;
        break;
    case 3:
        s->f21e = 0;
        s->f11c = 0;
        for (i = 0; i < 64; i++) {
            p3->x = 0;
            p3->y = 0;
            p3++;
        }
        break;
    case 4:
        s->f21e = 0;
        break;
    case -1:
        break;
    default:
        FUN_00171ad0(a);
        s->f1a = 0;
        for (i = 0; i < 64; i++) {
            p2->x = 0;
            p2->y = 0;
            p2++;
        }
        s->f11c = 0;
        for (i = 0; i < 64; i++) {
            p3->x = 0;
            p3->y = 0;
            p3++;
        }
        s->f21e = 0;
        r[0] = 0x100;
        r[1] = 0x200;
        r[2] = 0x400;
        r[3] = 0x800;
        break;
    }
}
