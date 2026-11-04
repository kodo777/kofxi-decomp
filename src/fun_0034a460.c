#include "symbols.h"

extern int FUN_003429b0(void *, void *);
extern char g_1dfbdd0[];

/* FUN_0034a460 0x34A460 */
int FUN_0034a460(int n, void *p)
{
    int i = 0;
    if (n > 0) {
        char *q = g_1dfbdd0;
        do {
            if (FUN_003429b0(p, q) == 0)
                return 1;
            i++;
            q += 0x20;
        } while (i < n);
    }
    return 0;
}
