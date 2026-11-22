/* NON-MATCHING best attempt: best 90.9%: same size; schedule only: ours loads g_1dedd80 before the t[i].b index math, lui regs of g_1dedd90/g_3d4068 swapped (v0/v1). Also tried (no change): locals i=g_1dedd90,t=g_3d4068 in either order reused as call args; d=t[i].b temp with p.b stored first (90.6%). Scheduler ignores source order here; candidate for permuter. Use s_4050c0 (g_4050c0 alias does not link). */
#include "symbols.h"

typedef struct { int a; int b; int pad[8]; } Ent28;
typedef struct { int a; int b; char name[8]; } Pkt;
extern Ent28 *g_3d4068;
extern void FUN_0034b300(void);

void FUN_00348af0(void)
{
    Pkt p;
    int d;
    FUN_001272d8(&p, 0, 16);
    d = g_3d4068[g_1dedd90].b;
    p.b = g_1dedd80;
    p.a = d;
    FUN_00129f70(p.name, s_4050c0, g_1dedd90, g_3d4068);
    g_1dedd80 = g_3d4068[g_1dedd90].b;
    FUN_0020fe58(g_1ddeab8, 12592, &p, 16);
    FUN_00347260((void *)FUN_0034b300);
}
