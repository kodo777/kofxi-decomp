#include "symbols.h"

extern int g_1dedd88;
extern char s_4050c0[];
void FUN_0034d7b0(void);

/* FUN_0034d730 0x34D730, 120 bytes: sends request 0x3130 (as FUN_00348740) */
void FUN_0034d730(void) {
    struct { int a; int b; char n[8]; } s;
    FUN_001272d8(&s, 0, 16);
    s.a = g_1dedd88;
    s.b = 0;
    FUN_00129f70(s.n, s_4050c0);
    g_1dedd80 = g_1dedd88;
    FUN_0020fe58(g_1ddeab8, 0x3130, &s, 16);
    net_setAwaitReplyNext(FUN_0034d7b0);
}
