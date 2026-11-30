#include "symbols.h"

extern void FUN_00127120(void *dst, void *src, unsigned int n);

/* heap_memmove 0x1A4A10, 240 bytes */
/* desc: Copies a memory block, handling overlap by copying in chunks from the end. */
void heap_memmove(unsigned char *dst, unsigned char *src, unsigned int n)
{
    unsigned int d;
    unsigned int rem;
    unsigned char *s;
    unsigned char *p;

    if (dst < src) {
        FUN_00127120(dst, src, n);
    } else if (src + n < dst) {
        FUN_00127120(dst, src, n);
    } else {
        d = dst - src;
        rem = n;
        if (d != 0) {
            s = src + n - d;
            p = dst + n - d;
            if (n >= d) {
                do {
                    FUN_00127120(p, s, d);
                    rem -= d;
                    s -= d;
                    p -= d;
                } while (rem >= d);
            }
            if (rem != 0) {
                FUN_00127120(dst, src, rem);
            }
        }
    }
}
