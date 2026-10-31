#include "symbols.h"

/* str_nextInt 0x34BAA0, 176 bytes */
int str_nextInt(char **pp)
{
    char *p = *pp;
    int n = 0;
    int v;
    if (p == 0) return 0;
    v = *p;
    if (v == 0) return 0;
    while (!((char)v >= '0' && (char)v <= '9')) {
        p++;
        v = *p;
        if (v == 0) return 0;
    }
    while ((v = *p) >= '0' && v <= '9') {
        n *= 10;
        p++;
        n += v - '0';
    }
    *pp = p;
    return n;
}
