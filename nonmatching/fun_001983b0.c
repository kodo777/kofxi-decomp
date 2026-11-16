/* NON-MATCHING best attempt: best 92.1%: jump table + extern len table (0x3de930) work, size identical; remaining diff: prologue (target tests a0 before move s0,a0, ours moves first; tried arg/p copies inside if) and flags/temp register swap (target flags in a2/temp t0; tried c/fl copies, decl order: worse 91.7-91.8%) */
#include "symbols.h"

extern unsigned char g_lzLenTbl[];
#define g_lenTbl g_lzLenTbl

/* FUN_001983b0 0x1983B0, 544 bytes: LZ-style unpack into a heap block */
char *FUN_001983b0(int *arg)
{
    char *base = 0;
    if (arg != 0) {
        base = (char *)heap_allocFirstFit64((*arg + 32) & -32);
        if (base != 0) {
            int *p = arg;
            unsigned char *src = (unsigned char *)p + 4;
            char *dst = base;
            do {
                unsigned char flags = *src++;
                int i = 0;
                do {
                    if (flags & 0x80) {
                        unsigned char b = *src++;
                        char *from = dst - (16 - ((b >> 4) & 0xf));
                        unsigned char len = g_lenTbl[b & 0xf];
                        *p -= len;
                        switch (len) {
                        case 16: *dst++ = *from++;
                        case 15: *dst++ = *from++;
                        case 14: *dst++ = *from++;
                        case 13: *dst++ = *from++;
                        case 12: *dst++ = *from++;
                        case 11: *dst++ = *from++;
                        case 10: *dst++ = *from++;
                        case 9: *dst++ = *from++;
                        case 8: *dst++ = *from++;
                        case 7: *dst++ = *from++;
                        case 6: *dst++ = *from++;
                        case 5: *dst++ = *from++;
                        case 4: *dst++ = *from++;
                        case 3: *dst++ = *from++;
                        case 2: *dst++ = *from++;
                        case 1: *dst++ = *from++;
                        }
                    } else {
                        *dst++ = *src++;
                        (*p)--;
                    }
                    flags <<= 1;
                    i = (unsigned char)(i + 1);
                } while (i < 8);
            } while (*p > 0);
        }
    }
    return base;
}
