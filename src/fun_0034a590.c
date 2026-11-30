#include "symbols.h"

extern int net_compareWideStrings(void *, void *);

/* net_getNameListFlagsFiltered 0x34A590, 384 bytes */
/* desc: Like net_getNameListFlags but gated by mode globals and per-entry flag bytes before setting each bit. */
unsigned char net_getNameListFlagsFiltered(void *a)
{
    unsigned char r = 0;
    int i;
    struct Ent34 *p;
    struct Ent34 *q;
    int j;

    if (!g_1dfbea9) {
        return 0;
    }
    if (!g_1dedd90) {
        return 0;
    }
    for (i = 0, p = g_9bef90; i < 20; i++, p++) {
        if (!net_compareWideStrings(a, p)) {
            switch (g_1dfbeaa) {
            case 1:
                r |= 1;
                break;
            case 2:
                if (p->b[32]) {
                    r |= 1;
                }
                break;
            }
        }
    }
    for (j = 0, q = g_9bece0; j < 20; j++, q++) {
        if (!net_compareWideStrings(a, q)) {
            switch (g_1dfbeab) {
            case 1:
                r |= 2;
                break;
            case 2:
            case 3:
                if (q->b[32]) {
                    r |= 2;
                }
                break;
            }
        }
    }
    return r;
}
