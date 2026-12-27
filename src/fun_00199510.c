/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define sys_getTimeMicros sys_getTimeMicros_shared_h
#define g_9bda28 g_9bda28_shared_h
#define sys_getTimeMicros sys_getTimeMicros_shared_h
#define sys_getTimeDiff sys_getTimeDiff_shared_h
#define heap_allocFirstFit64 heap_allocFirstFit64_shared_h
#include "symbols.h"
#undef sys_getTimeMicros
#undef g_9bda28
#undef sys_getTimeMicros
#undef sys_getTimeDiff
#undef heap_allocFirstFit64

unsigned int sys_getTimeMicros(void);
typedef struct {
    int size;
    unsigned char data[4];
} Packed199510;
extern unsigned int g_9bda28;
unsigned int sys_getTimeMicros(void);
unsigned int sys_getTimeDiff(unsigned int a, unsigned int b);
extern const unsigned char g_lzLenTbl[16];
void *heap_allocFirstFit64(int size);
#define PIECE2(k)      if (g_lzRem > 0) {          if ((unsigned char)(flags << (k)) & 0x80) {              code = (unsigned char)*g_lzSrc++;              from = g_lzDst - (16 - ((code >> 4) & 15));              n = g_lzLenTbl[code & 15];              g_lzRem -= n;              switch (n) {              case 16:                  *g_lzDst++ = *from++;              case 15:                  *g_lzDst++ = *from++;              case 14:                  *g_lzDst++ = *from++;              case 13:                  *g_lzDst++ = *from++;              case 12:                  *g_lzDst++ = *from++;              case 11:                  *g_lzDst++ = *from++;              case 10:                  *g_lzDst++ = *from++;              case 9:                  *g_lzDst++ = *from++;              case 8:                  *g_lzDst++ = *from++;              case 7:                  *g_lzDst++ = *from++;              case 6:                  *g_lzDst++ = *from++;              case 5:                  *g_lzDst++ = *from++;              case 4:                  *g_lzDst++ = *from++;              case 3:                  *g_lzDst++ = *from++;              case 2:                  *g_lzDst++ = *from++;              case 1:                  *g_lzDst++ = *from;              case 0:                  break;              }          } else {              *g_lzDst++ = *g_lzSrc++;              g_lzRem--;          }      }

/* FUN_00199510 0x199510, 6048 bytes */
void *FUN_00199510(Packed199510 *p, void **buf, unsigned int limit)
{
    static Packed199510 *g_lzCtx;
    static int g_lzRem;
    static char *g_lzSrc;
    static char *g_lzDst;
    char *from;
    unsigned char flags;
    int code;
    int n;
    unsigned int start = g_9bda28;

    if (*buf == 0) {
        g_lzCtx = p;
        g_lzRem = g_lzCtx->size;
        *buf = heap_allocFirstFit64((g_lzRem + 32) & ~31);
        g_lzSrc = (char *)&g_lzCtx->data[0];
        g_lzDst = *buf;
    }
    if (*buf == 0) {
        return 0;
    }
    do {
        flags = (unsigned char)*g_lzSrc++;
        PIECE2(0)
        PIECE2(1)
        PIECE2(2)
        PIECE2(3)
        PIECE2(4)
        PIECE2(5)
        PIECE2(6)
        PIECE2(7)
        if (g_lzRem <= 0) {
            g_lzSrc = 0;
            return *buf;
        }
    } while (sys_getTimeDiff(start, sys_getTimeMicros()) < limit);
    return 0;
}
