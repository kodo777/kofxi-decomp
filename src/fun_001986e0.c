#include "symbols.h"

extern char g_9bae00[];
extern unsigned char g_lzLenTbl[];

typedef struct LzSt {
    unsigned char fl;     /* 0 */
    int rem;              /* 4 */
    char *src;   /* 8 */
    char *dst;   /* 12 */
    unsigned limit;       /* 16 */
    int f20;              /* 20 */
    void (*cb)(void);     /* 24 */
} LzSt;

typedef struct LzCtx {
    int pad[4];
    LzSt *st;
} LzCtx;

#define COPY16(f, d) \
    switch (len) { \
    case 16: *dst++ = *f++; \
    case 15: *dst++ = *f++; \
    case 14: *dst++ = *f++; \
    case 13: *dst++ = *f++; \
    case 12: *dst++ = *f++; \
    case 11: *dst++ = *f++; \
    case 10: *dst++ = *f++; \
    case 9: *dst++ = *f++; \
    case 8: *dst++ = *f++; \
    case 7: *dst++ = *f++; \
    case 6: *dst++ = *f++; \
    case 5: *dst++ = *f++; \
    case 4: *dst++ = *f++; \
    case 3: *dst++ = *f++; \
    case 2: *dst++ = *f++; \
    case 1: *dst++ = *f++; \
    }

#define STEP(k) \
    if (st->rem > 0) { \
        if ((unsigned char)(flags << k) & 0x80) { \
            unsigned char b = (unsigned char)*src++; \
            unsigned char len = g_lzLenTbl[b & 0xf]; \
            char *from = dst - (16 - ((b >> 4) & 0xf)); \
            st->rem -= len; \
            COPY16(from, dst) \
        } else { \
            *dst++ = *src++; \
            st->rem--; \
        } \
    }

/* file_unpackLzTask 0x1986E0, 3632 bytes: LZ unpack, 8 flag bits per group */
/* desc: task that LZ-decompresses data over several frames within a time limit and then runs the completion callback */
void file_unpackLzTask(LzCtx *ctx)
{
    LzSt *p;
    LzSt *st;
    unsigned limit;
    char *src;
    char *dst;
    unsigned char flags;
    int h = g_9bda28;
    unsigned char *g = (unsigned char *)g_9bae00;

    if (*(char *)&g_9bd4b0) {
        g[0x165] |= 1;
        task_destroy(ctx);
        p->limit = 0;
        p->f20 = 0;
        p->rem = 0;
        p->fl = 0;
        p->cb = 0;
        p->src = 0;
        return;
    }
    st = ctx->st;
    limit = st->limit;
    src = st->src;
    dst = st->dst;
    do {
        flags = (unsigned char)*src++;
        STEP(0)
        STEP(1)
        STEP(2)
        STEP(3)
        STEP(4)
        STEP(5)
        STEP(6)
        STEP(7)
        if (st->rem <= 0) {
            st->dst = dst;
            st->src = src;
            g[0x165] |= 1;
            task_destroy(ctx);
            if (st->cb) st->cb();
            st->limit = 0;
            st->f20 = 0;
            st->rem = 0;
            st->fl = 0;
            st->cb = 0;
            st->src = 0;
            return;
        }
    } while (sys_getTimeDiff(h, sys_getTimeMicros()) < limit);
    st->dst = dst;
    st->src = src;
}
