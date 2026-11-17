/* NON-MATCHING best attempt: split from the 0x194E10 row 2026-11-17 (re-scored after the split); attempt notes of the old row: best 84.1 pct: dispatcher+func_00195000/195020 match; 5 flag-test helpers (0x194e70..fb0) differ: target uses slti at + bnezl (li -1 in delay) and bnez/b/move branch tail, ours setcc or beqzl; tried ternary, if/else, r var, ||, negated if */
#include "symbols.h"

typedef int (*Fn194)(int, int, int);
extern unsigned char D_365BC0[];
extern Fn194 D_365EA0[];
extern char *g_9bd148;

int FUN_00194e70(int a, unsigned char b)
{
    if ((unsigned char)(b - 15) < 13 || (((unsigned char *)g_9bd148)[0x8c] & 0x10))
        return -1;
    return 0;
}
