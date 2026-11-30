#include "symbols.h"
extern void FUN_001004e8(void *, int, int, int, int, int);

typedef union {
    struct { unsigned short lo : 12; } h;
    struct { unsigned int pad : 12; unsigned int hi : 11; } w;
} Bf12;
typedef struct { unsigned short x : 9; unsigned short y : 7; } Bf9;
extern signed char g_9be478, g_9be480;
extern unsigned char g_9be488, g_9e95d0;
extern Bf12 g_9be6a8, g_9be6d0;
extern Bf9 g_9be6c8, g_9be6f0, g_9be700, g_9be7f0;
extern char g_9be690[];
extern char g_9be6b8[];

/* gfx_updateScreenOffset 0x1A1D50, 496 bytes */
/* desc: Rebuilds the display environment offsets when the screen position settings or display mode change. */
void gfx_updateScreenOffset(void)
{
    if (g_9be478 != g_9cb283 || g_9be480 != g_9cb284 || g_9be488 != g_9e95d0) {
        g_9be478 = g_9cb283;
        g_9be480 = g_9cb284;
        g_9be488 = g_9e95d0;
        if (g_9e95d0 != 0) {
            g_9be6a8.h.lo = g_9cb283 + 0x138;
            g_9be6a8.w.hi = g_9cb284 + 0x33;
            g_9be6d0.h.lo = g_9be6a8.h.lo;
            g_9be6d0.w.hi = g_9be6a8.w.hi;
        } else {
            FUN_001004e8(g_9be690, 0, 640, 448, g_9be478, g_9be480);
            FUN_001004e8(g_9be6b8, 0, 640, 448, g_9cb283, g_9cb284);
            g_9be6c8.x = 0x8C;
            g_9be6f0.x = 0x8C;
            g_9be700.x = 0x118;
            g_9be7f0.x = 0x118;
        }
    }
}
