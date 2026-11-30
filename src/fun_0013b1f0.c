#include "symbols.h"
extern int FUN_00128ef8(void);
#include "divcheck.h"

/* menu_shuffleBytes 0x13B1F0, 160 bytes */
/* desc: Shuffles the first n bytes of an array with many random adjacent swaps. */
void menu_shuffleBytes(unsigned char *p, int n)
{
    int i;
    int r;
    unsigned char t;

    for (i = 0; i < 10000; i++) {
        r = FUN_00128ef8() % n;
        if (r == n - 1) {
            t = p[0];
            p[0] = p[r];
            p[r] = t;
        } else {
            t = p[r + 1];
            p[r + 1] = p[r];
            p[r] = t;
        }
    }
}
