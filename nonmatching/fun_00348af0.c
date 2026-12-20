/* NON-MATCHING best attempt: no new gain: idx/e/val locals (uninitialized or assigned before p.a) all compile to the same 90.9% code; schedule unchanged. */
/* NON-MATCHING best attempt: best 90.9%: same size; schedule only: ours hoists lui/lw g_1dedd80 above the g_3d4068[g_1dedd90].b index math (target puts it after sll/addu), lui regs of g_1dedd90/g_3d4068 swapped (v0/v1). Rule part broken: tie-break order (rule 4 lui class / statement order) - lui g_1dedd80 should lose to the higher index-math chain but ours picks it first, so the pick seems decided after colouring or by register pressure, not by source order. Phase 2026-12-11 tried (no gain): char* g_3d4068 with *(int*)(base+i*0x28+4) (85.0%, operand order flips), *(volatile int*)&g_1dedd80 for p.b (90.9%, no change), p.b before p.a (84.9%). Earlier: opt_propagation off (90.9%), p.b first + opt_common_subs off (78.0%), static inline helper (90.9%), locals i/t as call args, d temp (90.6%). Permuter candidate. Use s_4050c0. */
/* NON-MATCHING best attempt: best 90.9%: same size; schedule only: ours loads g_1dedd80 before the t[i].b index math, lui regs of g_1dedd90/g_3d4068 swapped (v0/v1). Parked tier 2026-11-27 also tried (no change): opt_propagation off (90.9%), p.b stored first + opt_common_subs off (78.0%, breaks arg reuse), static inline helper for g_3d4068[g_1dedd90].b (90.9%). Earlier: locals i/t as call args, d temp with p.b first (90.6%). Scheduler ignores source order; permuter candidate. Use s_4050c0. */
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
    FUN_00129f70(p.name, s_4050c0, g_1dedd90, g_3d4068);
    g_1dedd80 = g_3d4068[g_1dedd90].b;
    FUN_0020fe58(g_1ddeab8, 12592, &p, 16);
    net_setAwaitReplyNext((void *)net_categoryEnterReply);
}
