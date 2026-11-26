/* NON-MATCHING best attempt: best 99.6%: plain double C unchanged; only prologue arg-move order differs (target a2->s0 first, then a0->s2, a1->s1). Parked tier 2026-11-26, 6 checks, all 99.6% except one: #pragma opt_propagation off (same), void *c with *(float *)c (same), register float *c (same), K&R definition with c declared first (same), two-store form *c = 1653.922 + g; *c = 1.0 + 0.15 * *c / 182.0 (98.5%, store kept, +4 bytes). Permuter never beat base score 30. Untried: opt_common_subs off / schedule-related pragmas, a,b as other pointer types (int * /struct), a static inline helper per output, g_9e9790..98 as a float[3] array view */
#include "symbols.h"

/* FUN_003034b0 0x3034B0, 336 bytes */
void FUN_003034b0(float *a, float *b, float *c)
{
    *a = 7.93951 + g_9e9790;
    *b = 139.915 + g_9e9794;
    *c = 1.0 + 0.15 * (float)(1653.922 + g_9e9798) / 182.0;
}
