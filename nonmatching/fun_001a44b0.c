/* NON-MATCHING best attempt: best 99.2%: structure identical, only start/p register swap (start in $12 vs target $11, p $11 vs $12); tried local decl order, p scope, while(n--) vs explicit counter */
#include "symbols.h"

/* FUN_001a44b0 0x1A44B0, 240 bytes */
int FUN_001a44b0(unsigned char *src, unsigned char *dst, int len, unsigned char *st)
{
    unsigned char *end = src + len;
    unsigned char n = *st;
    unsigned char *start = dst;
    unsigned char *p;

    if (src < end) {
        do {
            if (n) {
                if (n == 1) {
                    *dst = *src;
                    src++;
                    dst++;
                    n = 0;
                } else {
                    p = dst - *src;
                    src++;
                    while (n--) {
                        *dst++ = *p++;
                    }
                    n = 0;
                }
            } else {
                unsigned char b = *src;
                if ((b & 0xC0) == 0xC0) {
                    n = b & 0x3F;
                    src++;
                    if (n == 0) {
                        *st = n;
                        return dst - start;
                    }
                } else {
                    *dst = b;
                    src++;
                    dst++;
                }
            }
        } while (src < end);
    }
    *st = n;
    return -(dst - start);
}
