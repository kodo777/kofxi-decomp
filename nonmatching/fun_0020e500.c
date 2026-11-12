/* NON-MATCHING best attempt: best 99.9%: only operand order of addu a0,a0,s6 (base + p[0]*12) differs; tried base+idx*12 orderings, struct E array index, &base cast (worse). header proto changed to unsigned short *d, caller cast in fun_0034b230 */
#include "symbols.h"
#include "divcheck.h"

extern void FUN_0020e230(void *, int, int, int, int, int, int, int, int);

struct E { unsigned short a, b, c, step, d, e; };

void FUN_0020e500(int n, int mode, char *base, unsigned short *p)
{
    int step;
    int x;
    int div = 1;
    int digits = 0;
    int pad = 0;

    if (n > 0) {
        do {
            digits++;
            div *= 10;
        } while (n >= div);
    }
    if (digits == 0) {
        digits = 1;
    } else {
        div /= 10;
    }
    step = ((struct E *)base)[p[0]].step;
    x = p[1];
    if (mode == 4) {
        x -= step * digits;
    }
    if (mode == 7) {
        pad = 2 - digits;
    }
    if (mode == 8) {
        pad = 3 - digits;
    }
    while (pad-- != 0) {
        FUN_0020e230(base, p[0], x, p[2], p[3], p[4], p[5], p[6], p[7]);
        x += step;
    }
    while (digits-- != 0) {
        FUN_0020e230(base, p[0] + n / div, x, p[2], p[3], p[4], p[5], p[6], p[7]);
        n = n % div;
        div /= 10;
        x += step;
    }
}
