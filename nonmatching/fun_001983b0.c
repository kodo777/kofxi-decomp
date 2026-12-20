/* NON-MATCHING best attempt: no new gain: early arg==0 return, local pointer pp copy and local n=*arg all stay 92.1% (536/536); prologue beqz/lw order and i/temp reg swap unchanged. */
/* NON-MATCHING best attempt: best 92.1%: unsigned int c = flags at inner-loop head + flags = c << 1 + *(char *)src++ literal now reproduces target's andi a2,t0,0xff / sll a2 / andi t0,a2 flag copy exactly. Remaining: (1) prologue target beqz a0 then lw v1,0(a0) then move s0,a0 (ours move s0,a0 first, beqz s0); (2) one-off regalloc, target i=a3 + shared temp t0, ours temp a3 + i a4 (rest shifts by one). Tried: int i declared before flags (no change), int i at function top (89.4%). Next: permuter on this source, or a separate p copy so arg is not coalesced into s0 */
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
                    unsigned int c = flags;
                    if (c & 0x80) {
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
                        *dst++ = *(char *)src++;
                        (*p)--;
                    }
                    flags = c << 1;
                    i = (unsigned char)(i + 1);
                } while (i < 8);
            } while (*p > 0);
        }
    }
    return base;
}
