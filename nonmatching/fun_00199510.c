/* NON-MATCHING best attempt: best 65.2%: 8x unrolled LZ step, jump tables 0x3dec20-0x3dee94, g_lzLenTbl. 60.8->65.2 by: from = g_lzDst - (16-((b>>4)&0xf)) BEFORE len = tbl[b&0xf]; prologue g_lzRem=*ctx; g_lzCtx=ctx; alloc((g_lzRem+32)&-32) (rem forwarded, 1 lw); literal path uses the same local-d PUT(g_lzSrc). Global post-inc *g_lzDst++ is worse (reloads dst after sb, 7196 bytes). Still differs: prologue after call target lw g_lzCtx BEFORE sw *out (g_lzDst=*out=alloc() and *out=..;g_lzDst=*out both store first); body temps in t0-t2 vs ours a3/a4 (target keeps b in t2, len in t0); target stores src after sra (later), size 6108 vs 6044. Untried: src as int global, local char *src copy per block, from computed via int offset temp, alloc into a local then src computed before *out store */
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
            unsigned char b = *g_lzSrc++; \
            from = g_lzDst - (16 - ((b >> 4) & 0xf)); \
            len = g_lzLenTbl[b & 0xf]; \
            g_lzRem -= len; \
            COPY16(from) \
        } else { \
            g_lzRem--; \
            PUT(g_lzSrc) \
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
        g_lzRem = *ctx;
        g_lzCtx = ctx;
        g_lzDst = *out = (char *)heap_allocFirstFit64((g_lzRem + 32) & -32);
        g_lzSrc = (char *)(g_lzCtx + 1);
    }
    if (*out == 0)
        return 0;
    do {
        flags = *g_lzSrc++;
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
