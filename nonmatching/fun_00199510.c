/* NON-MATCHING best attempt: best 67.1%: start with --rodata 0x3dec20 0x3dee94 (the 8 jump tables; owned now, data region byte-identical, only code differs). Data layout is not the blocker: with the tables owned the old attempt (pragma opt_dead_code off) is 62.5% at the exact size 6044, every diff a register/scheduling word. Found 2026-12-25: the target keeps g_lzSrc in a0 across all 8 steps and sign-extends it (dsll32/dsra32 a0,0) at each step after a path merge = CW forwarding the stored global into the next read (MATCHING-TIPS 'extra dsll32/dsra32 after a sw'); ours reloads g_lzSrc after the copy path's sb stores. A local char *s (s = g_lzSrc; flags = *s++; g_lzSrc = s; b = *s++; g_lzSrc = s; literal *d = *s++; g_lzSrc = s) keeps it in a register: 67.1% but 5868 bytes (no sign-extends, beqzl rem-- remains). Literal path order in target: d = g_lzDst; rem-1; *d = *s; stores rem, dst, src, then a nop (label alignment). int g_lzSrc global: no gain (62.5%). Untried: what lets CW forward g_lzSrc past the sb stores (dst/from as unsigned char*, a restrict-like local for dst) */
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
            b = *s++; g_lzSrc = s; \
            from = g_lzDst - (16 - ((b >> 4) & 0xf)); \
            len = g_lzLenTbl[b & 0xf]; \
            g_lzRem -= len; \
            COPY16(from) \
        } else { \
            g_lzRem--; \
            { char *d = g_lzDst; *d = *s++; g_lzDst = d + 1; g_lzSrc = s; } \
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
        s = g_lzSrc; flags = *s++; g_lzSrc = s;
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
