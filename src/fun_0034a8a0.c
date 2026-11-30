#include "symbols.h"

extern int net_compareWideStrings(void *, void *);

int FUN_0034a8a0(unsigned short *a, void *b)
{
    int i;
    unsigned short *p;
    unsigned short *q;

    i = 0;
    p = a;
    q = p;
    do {
        if (net_compareWideStrings(b, q) == 0)
            return i;
        i++;
        q += 17;
    } while (i < 20);
    i = 0;
    do {
        if (*a == 0xffff)
            return i;
        i++;
        a += 17;
    } while (i < 20);
    return 255;
}
