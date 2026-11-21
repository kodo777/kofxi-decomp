/* NON-MATCHING best attempt: best 92.1% (retry 3 attempts, all worse): --rodata 0x3de940 0x3de984 gives jtbl. New tries: early returns (if(!arg) return 0; if(!base) return 0) + char *src + for(unsigned char i) -> 90.4% (extra b/v0 epilogue copies, prologue unchanged); static inline lz_unpack(p,dst) helper -> 88.1% (prologue still move s0,a0 before beqz). Literal copy must be lb (char src) while flags/b are lbu; objdiff a4..a7 = t0..t3 so only real reg diff is flags: target keeps zero-extended copy in a2 and shifts it (sll a2,a2; andi t0,a2,0xff), ours shifts t0 */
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
