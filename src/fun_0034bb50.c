#include "symbols.h"

static inline int isEnd(int c)
{
    return !(c != 0);
}

/* FUN_0034bb50 0x34BB50, 224 bytes */
void FUN_0034bb50(char *dst, char **pp)
{
    char *p = *pp;
    int v;
    if (p == 0) {
        *dst = 0;
        return;
    }
    v = *p;
    if (v == 0) {
        *dst = 0;
        return;
    }
    while ((char)v == ' ') {
        p++;
        v = *p;
        if (v == 0) {
            *dst = 0;
            return;
        }
    }
    while ((char)v != ':') {
        p++;
        v = *p;
        if (v == 0) {
            *dst = 0;
            return;
        }
    }
    p++;
    while (!isEnd(v = *p) && (char)v != ' ') {
        *dst = v;
        p++;
        dst++;
    }
    *dst = 0;
    *pp = p;
}
