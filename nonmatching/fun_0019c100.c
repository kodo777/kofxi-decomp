/* NON-MATCHING best attempt: best 63.3% (kept). Parked-tier 2026-11-25 with #pragma opt_rebuildconditionals off: switch(case1/case0) 8.3% (case 0 tested first, extra beq/nop); if-chain with 'return g_9bd4f8' in ==1 path 34.6% (no extension, bne/nop/bnezl); 'signed char r; if(==1) r=1; else if(==0) return 0; else return -1; return r;' 51.7% (no dsll32/dsra32, -1 path folded into bnezl delay slot, 40 bytes). Not yet tried: saved if-chain + pragma alone (the optsweep form), return type int/long with char local only in ==1 path. */
/* NON-MATCHING best attempt (63.3%): char return + if-chain; CW turns ==0/else -1 into sltu/negu.
   A signed char result local (r=1/0/-1; return r as long) DOES produce the dsll32/dsra32 24 pair (30%, extension at the shared tail). */
#include "symbols.h"

/* FUN_0019c100 0x19C100, 48 bytes */
char FUN_0019c100(void)
{
    if (g_9bd4f8 == 1) {
        return 1;
    }
    if (g_9bd4f8 == 0) {
        return 0;
    }
    return -1;
}
