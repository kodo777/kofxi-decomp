/* NON-MATCHING best attempt: best 60.8%: 8x unrolled LZ step (flags bit, 16-case fallthrough switch copy, jump tables 0x3dec20-0x3dee94, len table g_lzLenTbl). Globals g_lzSrc/Dst/Rem at 0x9bd4c0/c8/d0 plain (volatile worse: 16%). Local dst per byte (char *d=g_lzDst; *d=..; g_lzDst=d+1) got size to 6116 vs 6044; still differs in prologue order (target: rem load before src store, CSE of rem/src across block, extra dsll32/dsra32 of src in blocks k>=1). Untried: src as int global, rem local CSE variants, ordering of ctx init */
#include "symbols.h"

extern unsigned char g_lzLenTbl[];
extern int *g_lzCtx;
extern char *g_lzSrc;
extern char *g_lzDst;
extern int g_lzRem;

#define PUT(f) { char *d = g_lzDst; *d = *f++; g_lzDst = d + 1; }

#define COPY16(f) \
    switch (len) { \
    case 16: PUT(f) \
    case 15: PUT(f) \
    case 14: PUT(f) \
    case 13: PUT(f) \
    case 12: PUT(f) \
    case 11: PUT(f) \
    case 10: PUT(f) \
    case 9: PUT(f) \
    case 8: PUT(f) \
    case 7: PUT(f) \
    case 6: PUT(f) \
    case 5: PUT(f) \
    case 4: PUT(f) \
    case 3: PUT(f) \
    case 2: PUT(f) \
    case 1: PUT(f) \
    }

#define STEP(k) \
    if (g_lzRem > 0) { \
        if ((unsigned char)(flags << k) & 0x80) { \
            unsigned char b = (unsigned char)*g_lzSrc++; \
            len = g_lzLenTbl[b & 0xf]; \
            from = g_lzDst - (16 - ((b >> 4) & 0xf)); \
            g_lzRem -= len; \
            COPY16(from) \
        } else { \
            char *s = g_lzSrc; char *d = g_lzDst; \
            *d = *s; g_lzSrc = s + 1; g_lzDst = d + 1; \
            g_lzRem--; \
        } \
    }

/* FUN_00199510 0x199510, 6048 bytes: LZ unpack into a heap block */
int FUN_00199510(int *ctx, char **out, unsigned limit)
{
    int h = g_9bda28;
    unsigned char flags;
    unsigned char len;
    char *from;

    if (*out == 0) {
        g_lzCtx = ctx;
        g_lzRem = ctx[0];
        *out = (char *)heap_allocFirstFit64((ctx[0] + 32) & -32);
        g_lzDst = *out;
        g_lzSrc = (char *)(g_lzCtx + 1);
    }
    if (*out == 0)
        return 0;
    do {
        flags = (unsigned char)*g_lzSrc++;
        STEP(0)
        STEP(1)
        STEP(2)
        STEP(3)
        STEP(4)
        STEP(5)
        STEP(6)
        STEP(7)
        if (g_lzRem <= 0) {
            g_lzSrc = 0;
            return (int)*out;
        }
    } while (FUN_0019f5f0(h, FUN_0019f600()) < limit);
    return 0;
}
