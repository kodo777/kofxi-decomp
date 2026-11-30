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

typedef struct HitOwner {
    char pad0[0xEC];
    unsigned short ec;
    char pad1[0x3B0 - 0xEE];
    HitSlot slot[2];
} HitOwner;

/* desc: Copies a passed command entry into the actor's first or second command slot. */
void actor_storeCmdSlot(HitOwner *arg0, char *arg1, char arg2) {
    int idx;

    idx = 0;
    switch (*(unsigned char *)(arg1 + 33)) {
    case 0:
    case 2:
        idx = 0;
        break;
    case 1:
    case 3:
        idx = 1;
        break;
    }
    arg0->slot[idx].e = *(unsigned char *)(arg1 + 34);
    arg0->slot[idx].f = *(unsigned char *)(arg1 + 35);
    arg0->slot[idx].g = arg2;
    arg0->slot[idx].b = *(unsigned short *)(arg1 + 0);
    arg0->slot[idx].c = *(unsigned short *)(arg1 + 2);
    arg0->slot[idx].h = 0x10;
    arg0->slot[idx].d = *(unsigned short *)(arg1 + 0x1A);
    arg0->slot[idx].j = *(unsigned short *)(arg1 + 8);
    arg0->slot[idx].k = *(unsigned short *)(arg1 + 4);
    arg0->slot[idx].i = 1 << *(unsigned char *)(arg1 + 32);
    arg0->slot[idx].a = *(unsigned short *)(arg1 + 0x1C);
    arg0->slot[idx].flags = 0;
    arg0->slot[idx].w8 = arg0->ec;
    if (*(unsigned short *)(arg1 + 0xE) & 1) {
        arg0->slot[idx].flags |= 1;
    }
}
