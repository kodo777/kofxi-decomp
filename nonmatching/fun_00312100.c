/* NON-MATCHING best attempt: best 97.5%: volatile views of BOTH globals (*(int *volatile *)&g_1d50990 into local p first, then *(volatile int *)&g_1d4d920 in the index) fix the load order (52.9 -> 66.4 stride only -> 97.5 both). Left: only the arg masks are swapped (ours masks b into v1 first, target masks a into v1 first, b into a1 later). Next: mask a first, e.g. index (a & 0xff) * s + (b & 0xff), u8 locals declared a-first, or unsigned char params */
#include "symbols.h"

/* FUN_00312100 0x312100, 64 bytes */
int FUN_00312100(int a, int b)
{
    int *p = *(int *volatile *)&g_1d50990;
    return ~p[(b & 0xff) + (a & 0xff) * *(volatile int *)&g_1d4d920] != 0;
}
