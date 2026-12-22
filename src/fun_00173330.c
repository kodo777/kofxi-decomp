#define g_padSlots g_padSlots_symbols_h
#define FUN_00173330 FUN_00173330_funcs_h
#include "symbols.h"
#include "port.h"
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
    Slot173330 *p;
    unsigned short acc;
    unsigned short h;
    struct { unsigned short a, b; } *q;
    int j;
    int n;

    pad_slotAccessStub();
    p = &g_padSlots[i];
    if (a & 0xF0) a &= 0xFF0F;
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
        h = p->head;
        p->e[h].b = a;
        p->e[h].a = b;
    } else {
        p->e[h].a++;
    }
    n = (unsigned short)b;
    n = n <= 64 ? n : 64;
    for (j = 0; j < n; j++) {
        p->head2 = (unsigned short)(p->head2 + 1) % 64;
        q = (void *)&p->e2[p->head2];
        q->b = a;
        q->a = 1;
        p->cnt++;
        if (p->cnt >= 8) p->cnt = 7;
    }
    p->f22c = 1;
    /* port: no value on the PS2 (v0 as left); the only caller, 0x16A050, discards it */
    PORT_RETURN(0)
}
