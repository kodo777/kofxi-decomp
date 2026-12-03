#include "symbols.h"

extern int g_1d347a0[];
extern int stage_findNode(int *a, int *b);

/* stage_parseSection9 0x3090F0, 352 bytes */
/* desc: Parses the section after section 8: three view layer indices, their camera nodes and the following tables. */
void stage_parseSection9(int *pp)
{
    int *p = (int *)*pp;
    int *q;
    int *r;
    int *s;

    if ((int)p & 0xf) {
        do {
            p = (int *)(*pp + 1);
            *pp = (int)p;
        } while ((int)p & 0xf);
    }
    g_1d34748 = g_1d34790 = p[0];
    g_1d34740 = g_1d34788 = p[1];
    g_1d34738 = g_1d34780 = p[2];
    q = p + 4;
    g_1d34778 = (L30d680 *)stage_findNode(g_1d347a0, q);
    g_1d34770 = stage_findNode(g_1d347a0, q + 8);
    g_1d34768 = stage_findNode(g_1d347a0, q + 16);
    r = q + 24;
    g_1d34760 = (int)r;
    g_1d34758 = (int)(q + 56);
    g_1d34750 = (int)(q + 88);
    if (q[24] != -1) {
        g_1d34730 = (int)r;
    }
    s = (int *)g_1d34758;
    if (*s != -1) {
        g_1d34728 = (int)s;
    }
    s = (int *)g_1d34750;
    if (*s != -1) {
        g_1d34720 = (int)s;
    }
    *pp = (int)(q + 120);
}
