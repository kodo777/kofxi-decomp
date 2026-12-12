/* NON-MATCHING best attempt: best 94.9%: param 'unsigned short a' (funcs.h proto hidden via #define FUN_00173330 FUN_00173330_funcs_h around the include) + acc reused as result ('if (a) acc |= a; else acc = a; p->cur = acc;') matches the whole A/B swap and r block incl. the b/else-andi shape (92.3 -> 94.9; acc-reuse alone with int a gave 92.1). Remaining, none of them a scheduler-tie issue: (1) prologue: target re-truncates a (andi v1,s1 / andi a0,v1,0xf0, and 0xff0f from raw s1) while the ushort param CSEs a single andi a1,s1 that also feeds 0xff0f -> try int param with an explicit (unsigned short)a only in the 0xF0 test, keeping acc reuse; g_padSlots lui/addiu scheduling follows from that. (2) clamp n>64: ours bnezl over 'li 64' with j=0 duplicated into both paths; target beqzl with li in the delay slot and j=0 in blez delay = branch shape/j-init placement, not scheduling (try while loop / j=0 after clamp / n = b > 64 ? 64 : b). (3) e[head] address addu v1,a0 vs target a0,v1 (direct p->e[p->head].b/.a gets the order but reloads head twice). */
#define g_padSlots g_padSlots_symbols_h
#define FUN_00173330 FUN_00173330_funcs_h
#include "symbols.h"
#undef g_padSlots
#undef FUN_00173330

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

extern Slot173330 g_padSlots[];
extern volatile unsigned short g_9b48a0[][2];
extern volatile unsigned short g_9b48a2[][2];
extern void pad_slotAccessStub(void);

/* FUN_00173330 0x173330, 672 bytes */
int FUN_00173330(int i, unsigned short a, int b)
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

    pad_slotAccessStub();
    p = &g_padSlots[i];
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
        acc |= g_9b48a0[i][j];
        g_9b48a0[i][j] = g_9b48a2[i][j];
    }
    g_9b48a2[i][0] = a;
    if (a) acc |= a;
    else acc = a;
    p->prev = p->cur;
    p->cur = acc;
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
