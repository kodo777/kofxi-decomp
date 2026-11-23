/* NON-MATCHING best attempt: best 63.3%: char return + if-chain still folds ==0/else -1 into sltu/negu. New: signed char result local (r=1;else r=0;else r=-1; return r as long) emits the dsll32/dsra32 24 pair, but at the shared tail with bne/nop/bnezl layout (30%). Next: char local assigned only in the ==1 path with direct returns for 0/-1, or char-typed temp of the compared value; return g gave 46%. */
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
