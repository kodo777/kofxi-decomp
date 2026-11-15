/* NON-MATCHING best attempt: best 84.4%: s3 should hold &g_1dedddc0 from before clearBuf call (lui/addiu in prologue, n0/n4 loaded via s3, s2=s3 copy for entry ptr); ours folds n0/n4 to direct lui+lw and allocs h in s1; frame 0x3e0 vs 0x3f0 (s5 save missing in some variants). Tried: array vs struct global, local Hdr *h, decl order of locals (no effect), /20 divide (correct). */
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
extern int FUN_0034a460(int a);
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
    E0 *p;
    Hdr *h;
    unsigned int w;
    unsigned char t;
    E1 *q;

    clearBuf_1de4380();
    sel = 0xffff;
    h = &g_1dedddc0;
    g_1de4368 = h->n0 / 20;
    if (g_1dfbe70 < 5 && h->n4 != 0) {
        for (i = 0, p = (E0 *)h; i < h->n4; i++, p++) {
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
                if (g_3d4088[i].f40 == 1 && FUN_0034a460(g_1dfbe70) == 0) {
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
        q = &g_3d4088[sel];
        g_1de4308 = q->f44;
        if (g_1dfbea9 == 2 && q->f41 == 1) {
            g_1de4308 = g_1dfbea8;
        }
        q = &g_3d4088[sel];
        g_3d40b0 = q->f48;
        g_9e9500 = q->f43;
        if (g_9e9500 <= 0) {
            g_9e9500 = 1;
        }
        if (g_9e9500 >= 100) {
            g_9e9500 = 99;
        }
        FUN_00129f70(D_9e9570, g_3d4088[sel].b20);
        FUN_00127120(g_1dfbdd0 + (g_1dfbe70 << 5), &g_3d4088[sel], 0x20);
        g_1dfbe70 += 1;
        FUN_002099d0(FUN_00350250);
    } else if (g_1de4370 == g_1de4368) {
        Pkt pk;
        unsigned char v;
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
        pk.v = (((((g_1dfbeaa << 8) + v) << 8) + g_1dfbea9) << 8) + g_1dfbea8;
        FUN_00129f70(pk.s, s_9e9550);
        FUN_0020fe58(g_1ddeab8, 0x1110, &pk, 0x37c);
        FUN_00347260(FUN_00350150);
    } else {
        g_1de4370 += 1;
        FUN_002099d0(FUN_0034fc60);
    }
}
