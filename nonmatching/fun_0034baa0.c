/* NON-MATCHING best attempt: best 93.3%: only digit-loop scheduling differs (target hoists addiu v1,a1,-0x30 into branch delay slot, p++ before sll); tried while/for/do forms, int v + (char)v cast skip loop matches front half */
#include "symbols.h"

/* FUN_0034baa0 0x34BAA0, 176 bytes */
int FUN_0034baa0(char **pp)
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
    while (*p >= '0' && *p <= '9') {
        int d = *p - '0';
        p++;
        n = n * 10 + d;
    }
    *pp = p;
    return n;
}
