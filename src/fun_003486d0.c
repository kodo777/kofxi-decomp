#include "symbols.h"

struct S3486 { char pad[0x58]; int u58; int u5c; int u60; };
extern struct S3486 g_1dedddc0;
extern int g_1ddeab0;
extern unsigned char g_9e94f0;
extern int g_1dedd88;
extern int g_1dedd80;
extern char s_4050c0[];
extern void FUN_002099d0();
extern void net_requestCategoryList(void);

/* desc: Stores three values from the reply, clamping one to 1..99, and continues to the next request. */
void net_playerInfoReply(void) {
    int *p = (int *)&g_1dedddc0 + 0x58 / 4 - 0x58 / 4;
    int x, w, v;
    v = p[0x60 / 4];
    w = p[0x5c / 4];
    x = p[0x58 / 4];
    g_1ddeab0 = w;
    g_9e94f8 = v;
    g_9e94f0 = x;
    if ((unsigned char)v <= 0) { v = 1; g_9e94f8 = 1; }
    if ((unsigned char)v >= 100) { v = 99; g_9e94f8 = 99; }
    FUN_002099d0(FUN_00348740, v, x, w);
}

void FUN_00348740(void) {
    struct { int a; int b; char n[8]; } s;
    FUN_001272d8(&s, 0, 16);
    s.a = g_1dedd88;
    s.b = 0;
    FUN_00129f70(s.n, s_4050c0);
    g_1dedd80 = g_1dedd88;
    FUN_0020fe58(g_1ddeab8, 0x3130, &s, 16);
    net_setAwaitReplyNext(net_requestCategoryList);
}
