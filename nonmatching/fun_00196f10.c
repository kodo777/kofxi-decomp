/* NON-MATCHING best attempt: best 36.2%: interval-intersect midpoint of 8 shorts; target sign-extends each (short)(a-b) temp before slt, ours elides extends and hoists sums; tried short/int locals, casts, inline mx/mn helpers (not inlined) */
#include "symbols.h"

typedef struct { char pad[0x68]; short h68; short h6a; unsigned char b6c, b6d; } R;
extern short g_9bd118, g_9bd138, g_9bd098, g_9bd0b8;
extern short g_9bd110, g_9bd130, g_9bd090, g_9bd0b0;
extern unsigned char g_9bd0e8, g_9bd078;

/* FUN_00196f10 0x196F10, 352 bytes */
void FUN_00196f10(void) {
    short t0, a1, t1, a2;
    short x, y;
    x = g_9bd138 - g_9bd118;
    y = g_9bd0b8 - g_9bd098;
    t0 = x;
    if (x < y) t0 = y;
    x = g_9bd138 + g_9bd118;
    y = g_9bd0b8 + g_9bd098;
    a1 = x;
    if (y < x) a1 = y;
    x = g_9bd130 - g_9bd110;
    y = g_9bd0b0 - g_9bd090;
    t1 = x;
    if (x < y) t1 = y;
    x = g_9bd130 + g_9bd110;
    y = g_9bd0b0 + g_9bd090;
    a2 = x;
    if (y < x) a2 = y;
    ((R *)g_9bd0c8)->b6c = g_9bd0e8;
    ((R *)g_9bd0c8)->h68 = (t0 + a1) >> 1;
    ((R *)g_9bd0c8)->h6a = (t1 + a2) >> 1;
    ((R *)g_9bd0c8)->b6d = g_9bd078;
}
