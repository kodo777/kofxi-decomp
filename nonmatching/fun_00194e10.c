/* NON-MATCHING best attempt: best 84.1%: dispatcher+func_00195000/195020 match; 5 flag-test helpers (0x194e70..fb0) differ: target uses slti at + bnezl (li -1 in delay) and bnez/b/move branch tail, ours setcc or beqzl; tried ternary, if/else, r var, ||, negated if */
#include "symbols.h"

typedef int (*Fn194)(int, int, int);
extern unsigned char D_365BC0[];
extern Fn194 D_365EA0[];
extern char *g_9bd148;

short FUN_00194e10(int a, int b, unsigned char c)
{
    return D_365EA0[D_365BC0[c]](a, b, c);
}

int func_00194E60(int a, int b)
{
    return -1;
}

#define H(name, mask) \
int name(int a, unsigned char b) \
{ \
    if ((unsigned char)(b - 15) < 13 || (((unsigned char *)g_9bd148)[0x8c] & mask)) \
        return -1; \
    return 0; \
}
H(func_00194E70, 0x10)
H(func_00194EC0, 0x8)
H(func_00194F10, 0x4)
H(func_00194F60, 0x2)
H(func_00194FB0, 0x1)

int func_00195000(int a, unsigned char b)
{
    return b != 0x6f ? -1 : 0;
}

int func_00195020(int a, unsigned char b)
{
    return -((unsigned char)(b - 15) < 13);
}
