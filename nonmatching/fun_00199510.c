/* NON-MATCHING best attempt: best 65.2% (this session 62.3-62.5% with the optsweep pragma opt_dead_code off; same size 6044). TOOLING: no earlier attempt owned the 8 jump tables; next start must use --rodata 0x3dec20 0x3dee94 (17 words each, 16-aligned, 0x50 stride; strings from 0x3dee98 are another unit's). Found: prologue tail matches with p=alloc(); s=(char*)(g_lzCtx+1); *out=p; g_lzDst=p; g_lzSrc=s; (lw g_lzCtx hoisted above sw *out). Target stores g_lzCtx before g_lzRem but g_lzCtx=ctx; g_lzRem=*ctx; loads *ctx later than target. Literal path: target has beqz+nop, ours beqzl with rem-- in delay slot; moving g_lzRem-- after PUT grows code 96 bytes (worse). unsigned char b at function scope: no change. Still differs: copy-path temps t0-t2 (target) vs a3/a4 (ours), target sra before sw src. Untried: src as int global, local char *src copy per block, from via int offset temp, register keyword on b/len */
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
            b = *g_lzSrc++; \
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
#pragma push
#pragma opt_dead_code off
int FUN_00199510(int *ctx, char **out, unsigned limit)
{
    int h = g_9bda28;
    unsigned char b;
    unsigned char flags;
    unsigned char len;
    char *from;
    char *p;
    char *s;

    if (*out == 0) {
        g_lzCtx = ctx;
        g_lzRem = *ctx;
        p = (char *)heap_allocFirstFit64((g_lzRem + 32) & -32);
        s = (char *)(g_lzCtx + 1);
        *out = p;
        g_lzDst = p;
        g_lzSrc = s;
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
    } while (sys_getTimeDiff(h, sys_getTimeMicros()) < limit);
    return 0;
}
#pragma pop
