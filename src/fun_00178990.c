#include "symbols.h"
#include "divcheck.h"

/* desc: Moves a 16.16 value a fraction of the way to its target and returns 1 on arrival. */
int gfx_stepFixedToward(int a, int *p, int d) {
    int x = a >> 16;
    int y = *p >> 16;
    if (x != y) {
        *p += ((x - y) << 16) / d;
        return 0;
    }
    *p = a;
    return 1;
}
