/* NON-MATCHING best attempt: restart: rodata range end must be 0x3de988 (string s_3de988 follows jump table) */
#include "symbols.h"

static const unsigned char g_lenTbl[16] = { 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };

/* FUN_001983b0 0x1983B0, 544 bytes: LZ-style unpack into a heap block */
char *FUN_001983b0(int *p)
{
    char *base = 0;
    if (p != 0) {
        base = (char *)heap_allocFirstFit64((*p + 32) & -32);
        if (base != 0) {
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
