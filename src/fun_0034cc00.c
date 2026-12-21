#include "symbols.h"

struct Msg { int pad0; int n; char pad8[8]; char data[1]; };
extern struct Msg g_1dedddc0;
extern void FUN_0034bfa0(int, int, char *);
extern void FUN_0034cc70(void);

/* FUN_0034cc00 0x34CC00, 112 bytes */
#pragma opt_propagation off
void FUN_0034cc00(void)
{
    struct Msg *p = &g_1dedddc0;
    int n = p->n;
    char *d = p->data;
    int buf[4];

    FUN_0034bfa0(1, n, d);
    buf[0] = g_1dedd80;
    buf[2] = 0;
    buf[1] = 120;
    buf[3] = 1;
    FUN_0020fe58(g_1ddeab8, 0x3530, buf, 16);
    net_setAwaitReplyNext(FUN_0034cc70);
}
#pragma opt_propagation reset
