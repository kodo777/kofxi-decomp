/* NON-MATCHING best attempt: best 96.8%: pragma opt_addtogetherconstantpartsoftreeexpressions off (89.2%) + extern char g_1dedddc0[] with h=(Hdr *)g_1dedddc0 (n0 now via s3, 91.4%) + packet word k chain (k=0;k+=eaa;<<8;+=v;<<8;+=ea9;<<8;+=ea8) computed BEFORE pk.b/pk.a/g_1de4308/pk.c stores, pk.v=k last (packet block now exact, 96.8%). Left: loop init (target: move s5,zero in blez delay slot, s2/s1 after; ours s5 before blez; tried i=0 first and p=h first) and loop increment order s2 before s1; t0 vs a4 for p->f38; sel block f44 addu a3,s0,v0 (off+base) and target reloads g_3d4088 for f48/f43 after g_1de4308 store, ours CSEs a3 (bnel); clamp slti at vs slti v1 (>=100 compare) */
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
extern char g_1dedddc0[];
extern E1 *g_3d4088;
extern int g_1de4368;
extern int g_1dfbe70;
extern char g_1dfbdd0[];
extern char D_9e9570[];
extern char s_9e9550[];
extern void FUN_0020d6c0(void *a, void *b);
extern unsigned char net_getNameListFlags(void *a);
extern int net_isNameInList(int n, void *p);
extern unsigned char net_getNameListFlagsFiltered(void *a);
extern void net_sendCreateRoomRequest(void);
extern void net_autoMatchRetryRequestPage(void);
extern void net_createRoomReply(void);
extern void FUN_002099d0(void (*cb)(void));
extern void FUN_00127120(void *dst, void *src, int n);
extern void clearBuf_1de4380(void);

#pragma push
#pragma opt_addtogetherconstantpartsoftreeexpressions off
void FUN_0034fce0(void)
{
    int i;
    unsigned short sel;
    Hdr *h;
    E0 *p;
    unsigned int w;
    unsigned char t;
    E1 *q;

    h = (Hdr *)g_1dedddc0;
    clearBuf_1de4380();
    sel = 0xffff;
    g_1de4368 = h->n0 / 20;
    if (g_1dfbe70 < 5 && h->n4 != 0) {
        for (i = 0, p = (E0 *)h;i < h->n4; i++, p++) {
            FUN_0020d6c0(&g_3d4088[i], p->f0c);
            FUN_00129f70(g_3d4088[i].b20, p->f0c);
            w = p->f98;
            g_3d4088[i].f40 = p->f38;
            g_3d4088[i].f43 = w >> 16;
            g_3d4088[i].f44 = w;
            g_3d4088[i].f48 = p->f8;
            g_3d4088[i].f42 = net_getNameListFlags(&g_3d4088[i]);
            t = w >> 8;
            if (t != 0) {
                g_3d4088[i].f41 = t;
            }
            if (g_1dfbea9 == 1 || g_1dfbea8 == g_3d4088[i].f44
                || (g_1dfbea9 == 2 && g_3d4088[i].f41 == 1)) {
                if (g_3d4088[i].f40 == 1 && net_isNameInList(g_1dfbe70, &g_3d4088[i]) == 0) {
                    if (g_1dfbea9 != 0) {
                        if (!(net_getNameListFlagsFiltered(&g_3d4088[i]) & 1)) {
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
        g_1de4308 = g_3d4088[sel].f44;
        if (g_1dfbea9 == 2 && g_3d4088[sel].f41 == 1) {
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
        FUN_002099d0(net_sendCreateRoomRequest);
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
        k = 0;
        k += g_1dfbeaa;
        k <<= 8;
        k += v;
        k <<= 8;
        k += g_1dfbea9;
        k <<= 8;
        k += g_1dfbea8;
        pk.b = 0;
        pk.a = 1;
        g_1de4308 = g_1dfbea8;
        pk.c = 0;
        pk.v = k;
        FUN_00129f70(pk.s, s_9e9550);
        FUN_0020fe58(g_1ddeab8, 0x1110, &pk, 0x37c);
        net_setAwaitReplyNext(net_createRoomReply);
    } else {
        g_1de4370 += 1;
        FUN_002099d0(net_autoMatchRetryRequestPage);
    }
}
#pragma pop
