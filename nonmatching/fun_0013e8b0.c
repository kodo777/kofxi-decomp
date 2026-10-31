/* NON-MATCHING best attempt: best 94.2%: control flow/instruction count match, register allocation differs (target x in t1, temp v1/at; ours a4/a5/v0); tried locals int/short/register, hoisted globals, inline derefs */
#include "symbols.h"

/* FUN_0013e8b0 0x13E8B0, 240 bytes */
int FUN_0013e8b0(short *a, short *b, int c, int d)
{
    if (g_92f11c + c >= *a && g_92f11c + c >= *b && *a > *b) {
        return 2;
    }
    if (g_92f11c + d >= *a && g_92f11c + d >= *b && *a < *b) {
        return 1;
    }
    if (*a >= g_92f11e - c && *b >= g_92f11e - c && *a < *b) {
        return 2;
    }
    if (*a >= g_92f11e - d && *b >= g_92f11e - d && *b < *a) {
        return 1;
    }
    return 0;
}
