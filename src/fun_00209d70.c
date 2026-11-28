#include "symbols.h"

extern void FUN_0020eba0(char *a);
extern void FUN_002099d0(void *p);

void FUN_00209d70(int a, int b, char *c)
{
    int v = b;
    FUN_0020eba0(c);
    if (v > 12) {
        v = 255;
    }
    if (FUN_00209cc0(c, s_3ef8e0)) {
        v = 13;
    } else if (FUN_00209cc0(c, s_3ef8e8)) {
        v = 14;
    } else if (FUN_00209cc0(c, s_3ef8f0)) {
        v = 15;
    } else if (FUN_00209cc0(c, s_3ef900)) {
        v = 15;
    }
    g_1dfbe90 = v;
    g_1dfbe8c = g_92f78c;
    FUN_002099d0(FUN_00209e60);
}
