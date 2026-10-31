/* NON-MATCHING best attempt: best 98.4%: min(a,b) select; target defaults to b(f0) and bc1tl overrides with a(f2); ours defaults a and bc1fl. tried ternary both orders, if-assign (nop, 96.7%), if/else (87.9%), local decl order */
#include "symbols.h"

/* FUN_003410b0 0x3410B0, 192 bytes */
void FUN_003410b0(void)
{
    float b, a;
    g_1ddea98 = 0;
    g_1ddea9c = 0;
    a = 640.0f / (float)g_1ddeaa8;
    b = 448.0f / (float)g_1ddeaac;
    g_1ddea94 = (a <= b) ? a : b;
}
