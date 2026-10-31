#include "symbols.h"
#include "divcheck.h"

/* FUN_0020d850 0x20D850, 192 bytes */
void FUN_0020d850(short *out, unsigned int val)
{
    int n = 0;
    int div = 1;
    if (val != 0) {
        do {
            n++;
            div *= 10;
        } while (val >= div);
    }
    if (n == 0) {
        n = 1;
    } else {
        div = div / 10;
    }
    while (n != 0) {
        *out = val / div + 260;
        val = val % div;
        out++;
        div = div / 10;
        n--;
    }
    *(unsigned short *)out = 0xffff;
}
