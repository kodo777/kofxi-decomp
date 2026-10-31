/* NON-MATCHING best attempt: best 96.7%: 664 bytes now equal. Source shape found: SlotPair{u16 x,y} tab[64]/tab2[64] with for(i<64) loops (CW unrolls x8, i+=8), pointer locals p3,p2,r. Left: prologue a0/a1->s5/s4 moves scheduled later in ours, s2/s3 init order swapped; case 2 needs 'move a0,s2' copy + base s1 offsets (p2[] in case 2 gives copy but s2-based x/y/stores; s->tab gives s1 base but no copy). Untried: q=s->tab local in case 2, p2 decl first with p2[i] loop only. */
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
        x = p2[s->f1a].x;
        y = p2[s->f1a].y;
        for (i = 0; i < 64; i++) {
            p2[i].x = 0;
            p2[i].y = 0;
        }
        s->f1a = 1;
        p2[0].x = 0x8000;
        p2[0].y = 0xffff;
        p2[1].x = x;
        p2[1].y = y;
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
