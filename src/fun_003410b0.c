#include "symbols.h"

/* FUN_003410b0 0x3410B0, 192 bytes */
void FUN_003410b0(void)
{
    float b, a;
    g_1ddea98 = 0;
    g_1ddea9c = 0;
    a = 640.0f / (float)g_1ddeaa8;
    b = 448.0f / (float)g_1ddeaac;
    g_1ddea94 = (a > b) ? b : a;
}
