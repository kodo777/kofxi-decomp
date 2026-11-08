/* NON-MATCHING best attempt: best 85%: globals as 2D int[146] arrays match; layout differs: target places shared 'li -1; b end' block before body (body falls through to negu/end), ours puts return -1 after negu. Tried &&-chain, early returns, nested if/else */
#include "symbols.h"

extern char *FUN_0018d800();
extern unsigned char D_365BC0[];
extern int g_9bdbb8[][146];
extern int g_9bdbbc[][146];
extern char *g_9bdbc8[][146];

/* FUN_00197cf0 0x197CF0, 272 bytes */
short FUN_00197cf0(int a, int b)
{
    int f = g_9bdbb8[a][0];
    int g = g_9bdbbc[a][b];
    char *m = g_9bdbc8[a][b];
    if (f != 0) {
        if (g == 0)
            return -1;
        if (m == 0)
            return -1;
        else {
            char *o = *(char **)(m + 0x10);
            char *q = o + 0x314;
            unsigned char k;
            if (*(unsigned char *)(o + 0x3a6) != 0)
                return -1;
            else {
                char *r = q + 0x48;
                unsigned char *t;
                k = *(unsigned char *)(q + 0x49) - 0x70;
                if (k >= 16)
                    return -1;
                t = (unsigned char *)FUN_0018d800(*(unsigned short *)(*(char **)(r + 8) + 0xea), 2);
                return -(((unsigned char)(D_365BC0[(unsigned char)(t[k] + 0x80)] - 19)) >= 84);
            }
        }
    } else
        return -1;
}
