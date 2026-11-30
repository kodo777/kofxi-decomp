#include "symbols.h"

extern int net_compareWideStrings(void *, void *);

unsigned char FUN_0034a4e0(void *a)
{
    unsigned char r;
    int i;
    struct Ent34 *p;
    struct Ent34 *q;
    int j;

    i = 0;
    r = 0;
    p = g_9bef90;
    for (; i < 20; i++, p++) {
        if (net_compareWideStrings(a, p) == 0) {
            r |= 1;
            break;
        }
    }
    j = 0;
    q = g_9bece0;
    for (; j < 20; j++, q++) {
        if (net_compareWideStrings(a, q) == 0) {
            r |= 2;
            break;
        }
    }
    return r;
}
