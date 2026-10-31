#include "symbols.h"

void FUN_0020d910(unsigned short *dst, unsigned short *src) {
    int c = *src;
    if (c != 0xffff) {
        do {
            *dst = g_39a390[c];
            src++;
            c = *src;
            dst++;
        } while (c != 0xffff);
    }
    *dst = 0;
}
