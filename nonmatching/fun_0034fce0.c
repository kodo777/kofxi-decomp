/* NON-MATCHING best attempt: best 91.1%: fixed: h=&g_1dedddc0 BEFORE clearBuf call (s3 in prologue), Hdr *h declared before E0 *p (s2/s3 right), FUN_0034a460 takes (n, &g_3d4088[i]), sel block: local q=g_3d4088 for f44/f41/b20 but direct g_3d4088[sel] for f48/f43 (reload after g_1de4308 store), packet word as k=0; k+=eaa; k<<=8;... (gives move a3,zero + addu). Left: n0 still folded to lui+lw (n4 via s3 ok); loop i=0/p=h/off=0 init order; extra nop after sb f42; clamp slti v1 vs slti at; packet block scheduling (s_9e9550/sw 0x70 too early, ea8 loaded early) */
#include "symbols.h"

typedef struct E0 {
    int n0;
    int n4;
    int f8;
    char f0c[0x2c];
    int f38;
    char pad3c[0x5c];
    int f98;
    char pad9c[0xd8 - 0x9c];
} E0;

typedef struct E1 {
    char b00[0x20];
    char b20[0x20];
    unsigned char f40;
    unsigned char f41;
    unsigned char f42;
    unsigned char f43;
    unsigned char f44;
    char pad45[3];
    int f48;
} E1;

typedef struct Pkt {
    int a;
    int b;
    int c;
    char pad0c[0x44];
    char s[0x8c];
    int v;
    char padE0[0x37c - 0xe0];
} Pkt;

typedef struct Hdr { int n0; int n4; } Hdr;
extern Hdr g_1dedddc0;
extern E1 *g_3d4088;
extern int g_1de4368;
extern int g_1dfbe70;
extern char g_1dfbdd0[];
extern char D_9e9570[];
extern char s_9e9550[];
extern void FUN_0020d6c0(void *a, void *b);
extern unsigned char FUN_0034a4e0(void *a);
extern int FUN_0034a460(int n, void *p);
extern unsigned char FUN_0034a590(void *a);
extern void FUN_00350250(void);
extern void FUN_0034fc60(void);
extern void FUN_00350150(void);
extern void FUN_002099d0(void (*cb)(void));
extern void FUN_00127120(void *dst, void *src, int n);
extern void clearBuf_1de4380(void);

void FUN_0034fce0(void)
{
    int i;
    unsigned short sel;
    Hdr *h;
    E0 *p;
    unsigned int w;
    unsigned char t;
    E1 *q;

    h = &g_1dedddc0;
    clearBuf_1de4380();
    sel = 0xffff;
    g_1de4368 = h->n0 / 20;
    if (g_1dfbe70 < 5 && h->n4 != 0) {
        for (p = (E0 *)h, i = 0; i < h->n4; i++, p++) {
            FUN_0020d6c0(&g_3d4088[i], p->f0c);
            FUN_00129f70(g_3d4088[i].b20, p->f0c);
            w = p->f98;
            g_3d4088[i].f40 = p->f38;
            g_3d4088[i].f43 = w >> 16;
            g_3d4088[i].f44 = w;
            g_3d4088[i].f48 = p->f8;
            g_3d4088[i].f42 = FUN_0034a4e0(&g_3d4088[i]);
            t = w >> 8;
            if (t != 0) {
                g_3d4088[i].f41 = t;
            }
            if (g_1dfbea9 == 1 || g_1dfbea8 == g_3d4088[i].f44
                || (g_1dfbea9 == 2 && g_3d4088[i].f41 == 1)) {
                if (g_3d4088[i].f40 == 1 && FUN_0034a460(g_1dfbe70, &g_3d4088[i]) == 0) {
                    if (g_1dfbea9 != 0) {
                        if (!(FUN_0034a590(&g_3d4088[i]) & 1)) {
                            sel = i;
                        }
                    } else {
                        sel = i;
                    }
                }
            }
        }
    }
    if (sel != 0xffff) {
        q = g_3d4088;
        g_1de4308 = q[sel].f44;
        if (g_1dfbea9 == 2 && q[sel].f41 == 1) {
            g_1de4308 = g_1dfbea8;
        }
        g_3d40b0 = g_3d4088[sel].f48;
        g_9e9500 = g_3d4088[sel].f43;
        if (g_9e9500 <= 0) {
            g_9e9500 = 1;
        }
        if (g_9e9500 >= 100) {
            g_9e9500 = 99;
        }
        FUN_00129f70(D_9e9570, q[sel].b20);
        FUN_00127120(g_1dfbdd0 + (g_1dfbe70 << 5), &g_3d4088[sel], 0x20);
        g_1dfbe70 += 1;
        FUN_002099d0(FUN_00350250);
    } else if (g_1de4370 == g_1de4368) {
        Pkt pk;
        unsigned char v;
        int k;
        if (g_1dedd90 == 0) {
            v = g_9e94f0;
        } else {
            v = g_9e94f8;
        }
        FUN_001272d8(&pk, 0, 0x37c);
        pk.b = 0;
        pk.a = 1;
        g_1de4308 = g_1dfbea8;
        pk.c = 0;
        k = 0;
        k += g_1dfbeaa;
        k <<= 8;
        k += v;
        k <<= 8;
        k += g_1dfbea9;
        k <<= 8;
        pk.v = k + g_1dfbea8;
        FUN_00129f70(pk.s, s_9e9550);
        FUN_0020fe58(g_1ddeab8, 0x1110, &pk, 0x37c);
        FUN_00347260(FUN_00350150);
    } else {
        g_1de4370 += 1;
        FUN_002099d0(FUN_0034fc60);
    }
}
