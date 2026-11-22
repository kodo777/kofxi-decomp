/* NON-MATCHING best attempt: best 91.1%: history is ONE overlapping ushort array g_9b48a0 (x[1] is y[0]): ushort acc 0, loop j<2 {acc |= h[j]; h[j] = h[j+1];} then h[1] = a gives the target load/store order and keeps the or-with-zero (was 89.4%). Remaining: target builds a second base g_9b48a0+2 (separate t0/a2 regs; tried h pointer and a ushort[][2] view, both one base), r for a nonzero vs zero hoists andi a1,s1 above the loop (target does it in the else arm), clamp n>64 bnezl vs beqzl with j zero dup */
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
extern unsigned short g_9b48a0[];
extern void FUN_001717c0(void);

/* FUN_00173330 0x173330, 672 bytes */
int FUN_00173330(int i, int a, int b)
{
    unsigned short m;
    int acc2;
    Slot173330 *p;
    unsigned short *x;
    unsigned short *y;
    unsigned short acc;
    unsigned short r;
    unsigned short h;
    struct { unsigned short a, b; } *q;
    int n;
    int j;

    FUN_001717c0();
    p = &D_9B48C0[i];
    if ((unsigned short)a & 0xF0) a = (unsigned short)(a & 0xFF0F);
    m = a;
    if (m & 0x100) p->v[0] = b; else p->v[0] = 0;
    if (m & 0x200) p->v[1] = b; else p->v[1] = 0;
    if (m & 0x400) p->v[2] = b; else p->v[2] = 0;
    if (m & 0x800) p->v[3] = b; else p->v[3] = 0;
    if (m & 0x1000) p->v[4] = b; else p->v[4] = 0;
    if (m & 0x2000) p->v[5] = b; else p->v[5] = 0;
    acc = 0;
    for (j = 0; j < 2; j++) {
        acc |= ((unsigned short (*)[2])g_9b48a0)[i][j];
        ((unsigned short (*)[2])g_9b48a0)[i][j] = ((unsigned short (*)[2])g_9b48a0)[i][j + 1];
    }
    ((unsigned short (*)[2])g_9b48a0)[i][1] = a;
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
    if (!p->f222) p->held = p->cur;
    else p->held = 0;
    h = p->head;
    if (p->prev ^ p->cur) {
        p->head = (unsigned short)(h + 1) % 64;
        q = (void *)&p->e[p->head];
        q->b = a;
        q->a = b;
    } else {
        p->e[h].a++;
    }
    n = (unsigned short)b;
    if (n > 64) n = 64;
    for (j = 0; j < n; j++) {
        p->head2 = (unsigned short)(p->head2 + 1) % 64;
        q = (void *)&p->e2[p->head2];
        q->b = a;
        q->a = 1;
        p->cnt++;
        if (p->cnt >= 8) p->cnt = 7;
    }
    p->f22c = 1;
}
