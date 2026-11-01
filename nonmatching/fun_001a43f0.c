/* NON-MATCHING best attempt: best 89.3%: same size; only reg allocation differs (target keeps cnt in a3 separate from c in a2, k in v1, off reuses a2; ours puts cnt in a2 and k in a6). Tried: return-in-loop (helped), while(k--), separate temp, off local. Untried: cnt as unsigned char, c as int */
#include "symbols.h"

/* FUN_001a43f0 0x1A43F0, 192 bytes */
int FUN_001a43f0(unsigned char *src, unsigned char *dst)
{
    int n = 0;
    unsigned char c;
    int cnt;
    unsigned char *p;
    int t;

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
                unsigned char off = src[1];
                unsigned char k = cnt - 1;
                p = dst - off;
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
