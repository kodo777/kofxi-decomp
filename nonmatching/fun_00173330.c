/* NON-MATCHING best attempt: best 72.9%: p kept in a0 not v1 (target keeps p in v1 and computes it before the andi 0xf0 test), history-shift acc chain (a3 or/andi) and 2-reg shape differ, if/else sense of held/head-update branches differ; tried ternary vs if/else, ushort casts on ring index, acc chain forms */
#include "symbols.h"

typedef struct Slot173330 {
    char pad0[2];
    unsigned short prev;
    unsigned short cur;
    unsigned short press;
    unsigned short rel;
    unsigned short held;
    unsigned short padc;
    unsigned short v[6];
    unsigned short head;
    struct { unsigned short a, b; } e[64];
    unsigned short head2;
    struct { unsigned short a, b; } e2[64];
    unsigned short cnt;
    unsigned short f220;
    unsigned short f222;
    char pad1[0x22C - 0x224];
    unsigned short f22c;
} Slot173330;

extern Slot173330 D_9B48C0[];
extern unsigned short D_9B48A0[];
extern unsigned short D_9B48A2[];
extern void FUN_001717c0(void);

/* FUN_00173330 0x173330, 672 bytes */
void FUN_00173330(int i, unsigned short a, unsigned short b)
{
    Slot173330 *p;
    unsigned short *x;
    unsigned short *y;
    unsigned short acc;
    unsigned short r;
    int n;
    int j;

    FUN_001717c0();
    p = &D_9B48C0[i];
    if (a & 0xF0) a &= 0xFF0F;
    if (a & 0x100) p->v[0] = b; else p->v[0] = 0;
    if (a & 0x200) p->v[1] = b; else p->v[1] = 0;
    if (a & 0x400) p->v[2] = b; else p->v[2] = 0;
    if (a & 0x800) p->v[3] = b; else p->v[3] = 0;
    if (a & 0x1000) p->v[4] = b; else p->v[4] = 0;
    if (a & 0x2000) p->v[5] = b; else p->v[5] = 0;
    x = &D_9B48A0[i * 2];
    y = &D_9B48A2[i * 2];
    acc = 0 | x[0];
    x[0] = y[0];
    acc = acc | x[1];
    x[1] = y[1];
    y[0] = a;
    if (a) r = acc | a;
    else r = a;
    p->prev = p->cur;
    p->cur = r;
    p->press = p->cur & (p->prev ^ p->cur);
    p->rel = p->prev & (p->prev ^ p->cur);
    if (p->press | p->rel) {
        p->f220 = 16;
        p->f222 = 0;
    }
    if (p->f222) p->held = 0;
    else p->held = p->cur;
    if (p->prev ^ p->cur) {
        p->head = (unsigned short)(p->head + 1) % 64;
        p->e[p->head].b = a;
        p->e[p->head].a = b;
    } else {
        p->e[p->head].a++;
    }
    n = b;
    if (n > 64) n = 64;
    for (j = 0; j < n; j++) {
        p->head2 = (unsigned short)(p->head2 + 1) % 64;
        p->e2[p->head2].b = a;
        p->e2[p->head2].a = 1;
        p->cnt++;
        if (p->cnt >= 8) p->cnt = 7;
    }
    p->f22c = 1;
}
