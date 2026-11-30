#include "symbols.h"

extern int g_9bd170;

/* actor_boxCheckStateC00Off 0x195A30, 64 bytes */
/* desc: Box check handler that passes kinds outside 15-28 when state bits 0xC00 are clear. */
int actor_boxCheckStateC00Off(int a, unsigned char b)
{
    if (g_9bd170 & 0xC00) {
        return -1;
    }
    return -((unsigned char)(b - 15) < 14);
}
