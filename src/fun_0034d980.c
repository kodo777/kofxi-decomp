#include "symbols.h"
extern void FUN_002099d0(void *);
extern void FUN_0034db50(void);
extern void net_requestCategoryList(void);
extern char g_1dedddc0[];
typedef struct { int used; int id; char name[0x20]; } Slot;
extern Slot *g_3d4068;
extern int g_1de42c4, g_1de42c8, g_1de42cc, g_1de42d0, g_1de42d4;

void FUN_0034d980(void)
{
    int *p;
    int n;
    int i;
    int idx;
    int args[4];

    p = (int *)g_1dedddc0;
    clearBuf_1de4380();
    g_1de42c0[0] = -1;
    i = 0;
    n = p[1];
    g_1de42c4 = -1;
    g_1de42c8 = -1;
    g_1de42cc = -1;
    g_1de42d0 = -1;
    g_1de42d4 = -1;
    for (; i < n; i++) {
        idx = *(signed char *)(p + 3) - 0x31;
        g_3d4068[idx].used = 1;
        g_1de42c0[idx] = p[0x51];
        g_3d4068[idx].id = p[2];
        FUN_00129f70(g_3d4068[idx].name, p + 3);
        p += 0x61;
    }
    if (g_3d4068[g_1dedd90].used == 0) {
        FUN_002099d0(net_requestCategoryList);
        return;
    }
    FUN_001272d8(args, 0, 0x10);
    args[0] = g_3d4068[g_1dedd90].id;
    args[1] = g_1dedd80;
    FUN_00129f70(args + 2, s_4050c0);
    g_1dedd80 = g_3d4068[g_1dedd90].id;
    FUN_0020fe58(g_1ddeab8, 0x3130, args, 0x10);
    net_setAwaitReplyNext(FUN_0034db50);
}
