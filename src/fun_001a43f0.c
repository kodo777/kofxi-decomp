#include "symbols.h"

/* FUN_001a43f0 0x1A43F0, 192 bytes: byte-stream decompressor (0xC0|n: n==0 end, n==1 escaped
 * literal, else copy n bytes from dst - off), returns bytes written. Reusing c for the offset
 * byte gives the target's register coalescing. */
int FUN_001a43f0(unsigned char *src, unsigned char *dst)
{
    int n = 0;
    unsigned char c;
    int cnt;
    unsigned char *p;

    for (;;) {
        c = *src;
        if ((c & 0xC0) == 0xC0) {
            cnt = c & 0x3F;
            if (cnt == 0)
                return n;
            if (cnt == 1) {
                *dst = src[1];
                n++;
                src += 2;
                dst++;
            } else {
                unsigned char k;
                c = src[1];
                k = cnt - 1;
                p = dst - c;
                src += 2;
                if (cnt != 0) {
                    do {
                        *dst = *p;
                        n++;
                        p++;
                        dst++;
                    } while (k--);
                }
            }
        } else {
            *dst = c;
            src++;
            dst++;
            n++;
        }
    }
    return n;
}
