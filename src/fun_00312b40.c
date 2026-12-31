#include "symbols.h"
extern void gfx_drawPolygonCallback(void *p);

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct { int id; char buf[0x10C]; int a; void (*fn)(void *); } Ent312;
extern void *FUN_00127120(void *dst, void *src, int n);

/* gfx_queuePolygon 0x312b40, 224 bytes */
/* desc: Appends up to 16 vertices to the draw queue as a depth-keyed polygon entry. */
void gfx_queuePolygon(void *src, int n)
{
    Ent312 *e;
    if (g_1da29e0 >= 400) {
        ((Unal *)0)->v = 1;
    }
    if (n > 16) {
        ((Unal *)0)->v = 1;
    }
    e = (Ent312 *)&g_1da4df0[g_1da29e0++];
    e->a = (unsigned)(1000.0f * ((float *)src)[2]) + 0x80000000;
    e->fn = gfx_drawPolygonCallback;
    e->id = n;
    FUN_00127120(e->buf, src, n * 16);
}
