/* NON-MATCHING best attempt: best 97.9%: only the 4/5 tail differs (target: beqzl li 5; b end; li 4 in delay; ours has extra instr/shared-epilogue). Tried if/else orders, ternary, single-return var, r%2 forms */
#include "symbols.h"

extern float rand_unitFloat(void);
extern short g_9bda68;

/* FUN_0019ef10 0x19EF10, 336 bytes */
int FUN_0019ef10(int a)
{
    Side *s = &g_sides[a];
    int v = ((unsigned short *)s)[0x22 / 2];
    int r;

    if (v >= 2 && s->h24 == 0 && s->h26 == 0 && g_9bda68 < 10801 && g_9bda90[a] == 0)
        return 2;
    if (v + ((unsigned short *)s)[0x20 / 2] >= 6 && s->h24 == 0 && s->h26 == 0) {
        r = (int)(20.0f * rand_unitFloat());
        r = (r % 2 == 0) ? 5 : 4;
    } else if (v > 0 && g_9bda68 < 10801 && g_9bda90[a] == 0) {
        r = 1;
    } else {
        r = 3;
    }
    return r;
}
