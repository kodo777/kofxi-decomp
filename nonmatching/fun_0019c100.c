/* NON-MATCHING best attempt: no further gain: char/signed/unsigned char/int return with and without opt_rebuildconditionals off all stay 73.3% or lower (48/40 or 48/36); target dsll32/dsra32 sign-extension pair not emitted. */
/* NON-MATCHING best attempt: no further gain beyond 73.3%: exact saved form with signed char/int/char r, signed/unsigned return and return casts, with/without opt_rebuildconditionals off, keeps the missing sign-extension pair (40 vs 48 bytes). */
/* NON-MATCHING best attempt: no new gain: signed-char local/return and int-return with signed-char casts, with/without opt_rebuildconditionals off, stay 73.3% best (target 48 bytes/8 insns incl sign-extension pair; our saved int r form still 40 bytes). */
/* NON-MATCHING best attempt: best 73.3% (saved attempt kept). Tried 2026-12-16, idea: the target's ==1 path extends the constant-1 register (dsll32/dsra32 of v0, not v1), consistent with 'return g' where g is known ==1 and copy-propagated to the constant. 'switch(g){case 1: return g; case 0: return 0; default: return -1;}' 7.5% (cases reordered, compare after beqz); if-chain 'if(g==1) return g; if(g==0) return 0; return -1;' 46.2% without pragma (sltu/negu fold, no extension), 34.6% with opt_rebuildconditionals off (bne+nop, bnezl, no extension). The propagated extension never appeared; next: return type int/long with (signed char) cast of a local copy, or the saved int r=1 form with 'return (signed char)g' in the ==1 path. */
#include "symbols.h"

#pragma push
#pragma opt_rebuildconditionals off
/* FUN_0019c100 0x19C100, 48 bytes */
char FUN_0019c100(void)
{
    int r = 1;

    if (g_9bd4f8 != r) {
        if (g_9bd4f8 != 0) {
            return -1;
        }
        return 0;
    }
    return r;
}
#pragma pop
