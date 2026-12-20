/* this caller's gfx_queueSprite prototype takes the depth last (f12 either way; it fixes the argument move order) */
#define gfx_queueSprite gfx_queueSprite_funcs
#include "symbols.h"
#undef gfx_queueSprite
void gfx_queueSprite(int, int, int, int, int, int, int, int, int, int, int, int, float);

extern unsigned char g_9bac60[];
extern unsigned char g_9bb581[];

typedef struct {
    char pad0[0x19];
    unsigned char f19;
    char pad1A[2];
    unsigned int f1C;
    char pad20[4];
    float f24;
    float f28;
    char pad2C[0x10];
    short f3C;
    short f3E;
    short f40;
    short f42;
    unsigned char f44;
    unsigned char f45;
    unsigned short f46;
    unsigned short f48;
    char pad4A[0x62];
    unsigned char fAC;
    char padAD[3];
    int fB0;
} Obj1789E0;

/* FUN_001789e0 0x1789E0, 784 bytes */
int FUN_001789e0(Obj1789E0 *o)
{
    int color = 0xFFFFFF;
    int id = (o->f1C >> 12) - 1;
    int res;
    float fy, fx;
    int x, y;
    int w, h;
    int sx, sy;
    int flags;
    int alpha;

    g_9bac60[id] |= 0x80;
    if (!(g_9bac60[id] & 0x20)) {
        return 0;
    }
    if (o->f19 < g_9bb570) {
        if (*(signed char *)&g_9bb580[g_9bb570 * 2] != 0) {
            unsigned char c = 0xFF - g_9bb581[g_9bb570 * 2];
            color = c | ((c << 16) | (c << 8));
        }
    }
    res = result_getResData(id);
    if (res == 0) {
        return 1;
    }
    fx = o->f24;
    sx = o->f46;
    fy = o->f28;
    sy = o->f48;
    x = (int)fx - ((o->f40 * sx) >> 8);
    y = (int)fy - ((o->f42 * sy) >> 8);
    if (x >= 641 || x + (w = o->f3E) < 0) {
        return 1;
    }
    if (y >= 481 || y + (h = o->f3C) < 0) {
        return 1;
    }
    if (!(alpha = o->fAC)) {
        return 1;
    }
    if (!sx || !sy) {
        return 1;
    }
    flags = 0;
    color |= alpha << 24;
    {
        float depth = 0.01 * (o->f19 + 200);
        if (o->f44) {
            flags |= 1;
        }
        if (o->f45) {
            flags |= 2;
        }
        gfx_queueSprite(res, color, x, y, flags, (short)w, (short)h, (unsigned short)sx, (unsigned short)sy, o->fB0, (unsigned int)fx, (unsigned int)fy, depth);
    }
    return 1;
}
