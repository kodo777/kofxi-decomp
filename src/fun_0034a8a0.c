#include "symbols.h"

extern int net_compareWideStrings(void *, void *);

/* desc: Returns the slot holding a name, else the first empty slot, else 255. */
int net_findNameOrFreeSlot(unsigned short *a, void *b)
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
