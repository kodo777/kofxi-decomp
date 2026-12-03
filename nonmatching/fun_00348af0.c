/* NON-MATCHING best attempt: best 90.9%: same size; schedule only: ours loads g_1dedd80 before the t[i].b index math, lui regs of g_1dedd90/g_3d4068 swapped (v0/v1). Parked tier 2026-11-27 also tried (no change): opt_propagation off (90.9%), p.b stored first + opt_common_subs off (78.0%, breaks arg reuse), static inline helper for g_3d4068[g_1dedd90].b (90.9%). Earlier: locals i/t as call args, d temp with p.b first (90.6%). Scheduler ignores source order; permuter candidate. Use s_4050c0. */
#include "symbols.h"

typedef struct { int a; int b; int pad[8]; } Ent28;
typedef struct { int a; int b; char name[8]; } Pkt;
extern Ent28 *g_3d4068;
extern void net_categoryEnterReply(void);

static inline int cur_b(void)
{
    return g_3d4068[g_1dedd90].b;
}

void FUN_00348af0(void)
{
    Pkt p;
    FUN_001272d8(&p, 0, 16);
    p.a = cur_b();
    p.b = g_1dedd80;
    FUN_00129f70(p.name, s_4050c0, g_1dedd90, g_3d4068);
    g_1dedd80 = cur_b();
    FUN_0020fe58(g_1ddeab8, 12592, &p, 16);
    net_setAwaitReplyNext((void *)net_categoryEnterReply);
}
