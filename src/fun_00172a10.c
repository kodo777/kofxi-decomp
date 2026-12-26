/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_padSlots g_padSlots_shared_h
#define g_92ef30 g_92ef30_shared_h
#define rand_unitFloat rand_unitFloat_shared_h
#include "symbols.h"
#undef g_padSlots
#undef g_92ef30
#undef rand_unitFloat

extern unsigned short g_92ef30[5];
float rand_unitFloat(void);
typedef struct {
    unsigned short x;
    unsigned short y;
} Prec172a10;
typedef struct {
    unsigned short h00;
    short h02;
    short h04;
    short h06;
    short h08;
    short h0a;
    short h0c;
    short a14[6];
    unsigned short n;
    Prec172a10 rec[64];
    unsigned short n2;
    Prec172a10 rec2[64];
    unsigned short h21e;
    unsigned short h220;
    unsigned short h222;
    short a548[4];
    unsigned short h22c;
} Padrec172a10;
typedef struct {
    unsigned short h00;
    unsigned short h02;
    unsigned short h04;
    unsigned short h06;
    unsigned short h08;
    unsigned short h0a;
    unsigned short h0c;
    unsigned short a14[6];
    unsigned short n;
} Padst172a10;
void FUN_00172a10(int port);
extern Padrec172a10 g_padSlots[8];
extern Padrec172a10 g_charTbl[8];
extern unsigned short g_9b48a0[8][2];

/* FUN_00172a10 0x172A10, 1968 bytes */
/* desc: Per-frame pad mapping of a port: direction and button bits through the configured layout tables into the port history. */
void FUN_00172a10(int port)
{
    int l268;
    unsigned short dir = 0;
    unsigned short in = 0;
    unsigned short x262 = 0;
    unsigned short btn = 0;
    int i;
    int l252;
    int dirsel;
    int l244;
    int r;
    unsigned short x238 = 0;
    unsigned short map[5];
    unsigned short n;
    Padrec172a10 *p;
    Padst172a10 *b;
    Padst172a10 *q;
    Padst172a10 t;
    int dtab[4][4] = {
        {1, 2, 4, 8},
        {2, 1, 4, 8},
        {1, 2, 8, 4},
        {2, 1, 8, 4},
    };
    int btab[6][5] = {
        {256, 512, 1024, 2048, 4096},
        {256, 512, 1024, 2048, 4096},
        {256, 512, 1024, 2048, 4096},
        {256, 512, 1024, 2048, 4096},
        {256, 512, 1024, 2048, 4096},
        {256, 512, 1024, 2048, 4096},
    };

    p = &g_padSlots[port];
    b = (Padst172a10 *)&g_charTbl[port].h00;
    q = (Padst172a10 *)&p->h00;
    in = b->h04;
    if (in & 1) {
        dir |= 1;
    }
    if (in & 2) {
        dir |= 2;
    }
    if (q->h00 & 1) {
        if (in & 4) {
            dir |= 8;
        }
        if (in & 8) {
            dir |= 4;
        }
    } else {
        if (in & 4) {
            dir |= 4;
        }
        if (in & 8) {
            dir |= 8;
        }
    }
    dirsel = 0;
    if (q->h00 & 2) {
        dirsel |= 1;
    }
    if (q->h00 & 4) {
        dirsel |= 2;
    }
    for (i = 0; i < 4; i++) {
        if (dir & (1 << i)) {
            btn |= dtab[dirsel][i];
        }
    }
    map[g_92ef30[0]] = 256;
    map[g_92ef30[1]] = 512;
    map[g_92ef30[2]] = 1024;
    map[g_92ef30[3]] = 2048;
    map[g_92ef30[4]] = 4096;
    if (in & 256) {
        dir |= map[0];
    }
    if (in & 512) {
        dir |= map[1];
    }
    if (in & 1024) {
        dir |= map[2];
    }
    if (in & 2048) {
        dir |= map[3];
    }
    if (in & 4096) {
        dir |= map[4];
    }
    if (in & 8192) {
        dir |= 8192;
    }
    if (in & 16384) {
        dir |= 16384;
    }
    if (in & 32768) {
        dir |= 32768;
    }
    if (b->h06 & 256) {
        x238 |= map[0];
    }
    if (b->h06 & 512) {
        x238 |= map[1];
    }
    if (b->h06 & 1024) {
        x238 |= map[2];
    }
    if (b->h06 & 2048) {
        x238 |= map[3];
    }
    if (b->h06 & 4096) {
        x238 |= map[4];
    }
    if (b->h06 & 8192) {
        x238 |= 8192;
    }
    if (b->h06 & 16384) {
        x238 |= 16384;
    }
    if (b->h06 & 32768) {
        x238 |= 32768;
    }
    if (q->h00 & 8) {
        for (i = 0; i < 4; i++) {
            if (x238 & (256 << i)) {
                r = (int)(rand_unitFloat() * 40.0f) & 3;
                p->a548[i] = 256 << r;
            }
            if (dir & (256 << i)) {
                btn |= p->a548[i];
            }
        }
        btn |= dir & 4096;
    } else {
        l244 = 0;
        for (i = 0; i < 5; i++) {
            if (dir & (256 << i)) {
                btn |= btab[0][i];
            }
        }
    }
    btn |= dir & 8192;
    btn |= dir & 16384;
    btn |= dir & 32768;
    if (btn & 256) {
        if (q->a14[0] < 0xFFFF) {
            q->a14[0]++;
        }
    }
    if (btn & 512) {
        if (q->a14[1] < 0xFFFF) {
            q->a14[1]++;
        }
    }
    if (btn & 1024) {
        if (q->a14[2] < 0xFFFF) {
            q->a14[2]++;
        }
    }
    if (btn & 2048) {
        if (q->a14[3] < 0xFFFF) {
            q->a14[3]++;
        }
    }
    if (btn & 4096) {
        if (q->a14[4] < 0xFFFF) {
            q->a14[4]++;
        }
    }
    if (btn & 8192) {
        if (q->a14[5] < 0xFFFF) {
            q->a14[5]++;
        }
    }
    t.h02 = q->h04;
    t.h04 = btn;
    t.h06 = (t.h02 ^ t.h04) & t.h04;
    t.h08 = (t.h02 ^ t.h04) & t.h02;
    x262 = 0;
    for (i = 1; i < 2; i++) {
        g_9b48a0[port][i - 1] = g_9b48a0[port][i];
    }
    g_9b48a0[port][1] = t.h06 & 0x3F00;
    for (i = 0; i < 2; i++) {
        x262 |= g_9b48a0[port][i];
    }
    q->h02 = q->h04;
    q->h04 = btn;
    q->h06 = (q->h02 ^ q->h04) & q->h04;
    q->h08 = (q->h02 ^ q->h04) & q->h02;
    q->h0c = 0;
    if (t.h06) {
        q->h0c = x262;
    }
    if (q->h06 | q->h08) {
        p->h220 = 16;
        p->h222 = 0;
    }
    if (p->h222 == 0) {
        q->h0a = q->h04;
    } else {
        q->h0a = 0;
    }
    n = p->n;
    if (q->h02 ^ q->h04) {
        n++;
        p->n = n % 64;
        n = p->n;
        p->rec[n].y = q->h04;
        p->rec[n].x = 1;
    } else if (p->rec[n].x < 0x8000) {
        p->rec[n].x++;
    } else {
        n++;
        p->n = n % 64;
        n = p->n;
        p->rec[n].y = q->h04;
        p->rec[n].x = 1;
    }
    n = p->n2;
    n++;
    p->n2 = n % 64;
    n = p->n2;
    p->rec2[n].y = q->h04;
    p->rec2[n].x = 1;
    p->h21e++;
    if (p->h21e >= 8) {
        p->h21e = 7;
    }
}
