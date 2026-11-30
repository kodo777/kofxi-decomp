#include "symbols.h"

extern int net_compareWideStrings(void *, void *);

/* desc: Compares a wide-string name against two 20-entry lists and returns a bitmask (1 = in first list, 2 = in second). */
unsigned char net_getNameListFlags(void *a)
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
