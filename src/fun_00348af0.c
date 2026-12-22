#include "symbols.h"

typedef struct { int a; int b; int pad[8]; } Ent28;
typedef struct { int a; int b; char name[8]; } Pkt;
extern Ent28 *g_3d4068;
extern void net_categoryEnterReply(void);

void FUN_00348af0(void)
{
    Pkt p;
    FUN_001272d8(&p, 0, 16);
    p.a = g_3d4068[g_1dedd90].b;
    p.b = g_1dedd80;
    FUN_00129f70(p.name, s_4050c0);
    g_1dedd80 = g_3d4068[g_1dedd90].b;
    FUN_0020fe58(g_1ddeab8, 12592, &p, 16);
    net_setAwaitReplyNext((void *)net_categoryEnterReply);
}
