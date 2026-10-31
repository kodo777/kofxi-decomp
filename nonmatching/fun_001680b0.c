/* NON-MATCHING best attempt: best 92.2%: switch(type) on arg1+33 codegen differs (target tests 3,1,2,0 with t0=0 in delay slot, ours uses extra move via v1; flags-ptr addiu hoisted early in ours). Tried case orders (0,2,1,3 / 3,1,2,0), default case, explicit init, struct HitSlot, fl ptr inside if. */
#include "symbols.h"

typedef struct HitSlot {
    int a;
    int flags;
    unsigned short w8;
    unsigned short b;
    unsigned short c;
    unsigned short d;
    unsigned char e, f, g, h, i;
    unsigned char pad;
    unsigned short j;
    char k;
    char pad2;
} HitSlot;

void FUN_001680b0(char *arg0, char *arg1, char arg2) {
    int idx;
    HitSlot *p;
    int *fl;

    idx = 0;
    switch (*(unsigned char *)(arg1 + 33)) {
    case 0:
        idx = 0;
        break;
    case 2:
        idx = 0;
        break;
    case 1:
        idx = 1;
        break;
    case 3:
        idx = 1;
        break;
    }
    p = (HitSlot *)(arg0 + 0x3B0) + idx;
    p->e = *(unsigned char *)(arg1 + 34);
    p->f = *(unsigned char *)(arg1 + 35);
    p->g = arg2;
    p->b = *(unsigned short *)(arg1 + 0);
    p->c = *(unsigned short *)(arg1 + 2);
    p->h = 0x10;
    p->d = *(unsigned short *)(arg1 + 0x1A);
    p->j = *(unsigned short *)(arg1 + 8);
    p->k = *(unsigned short *)(arg1 + 4);
    p->i = 1 << *(unsigned char *)(arg1 + 32);
    p->a = *(unsigned short *)(arg1 + 0x1C);
    p->flags = 0;
    p->w8 = *(unsigned short *)(arg0 + 0xEC);
    fl = &p->flags;
    if (*(unsigned short *)(arg1 + 0xE) & 1) {
        *fl |= 1;
    }
}
