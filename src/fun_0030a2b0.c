#include "symbols.h"

extern int g_1d320c0;
int stage_isBoxCulled(void *);

typedef struct Inner {
    char pad0[0x24];
    unsigned flags;
    char pad1[0x30 - 0x28];
    char m30[0x110 - 0x30];
    int f110, f114, f118, f11c, f120;
    char pad2[0x17c - 0x124];
    int f17c;
} Inner;

typedef struct Outer {
    char pad0[0x10];
    Inner *in;
    char pad1[0x20 - 0x14];
    char buf[0x94];
    int b4;
    int b8;
} Outer;

/* stage_drawMeshCulled32 0x30A2B0, 320 bytes */
/* desc: Transforms and draws a mesh with 32-byte output vertices unless its bounding box is off screen. */
void stage_drawMeshCulled32(Outer *a)
{
    Inner *s = a->in;
    if (s->f11c != 0) {
        int t, v;
        FUN_00103418(g_1d31f00, (void *)g_1d320c0, a->buf);
        if (a->in->flags & 0x4000000) {
            FUN_00103418(g_1d31f00, g_1d31f00, g_1d31ec0);
        }
        if (s->f118 != 0 || stage_isBoxCulled(s->m30) == 0) {
            g_1d21e18 += s->f11c;
            v = s->f118;
            if (v == 0) v = s->f114;
            FUN_00309ca0(g_1d21e50, g_1d31f00, v, s->f110);
            stage_uploadMeshTexture(s->f17c);
            v = s->f11c;
            stage_copyIndexedVerts32((char *)a->b8, g_1d21e50, (unsigned short *)s->f120, v);
            t = g_1d21e30;
            g_1d21e30 = t + s->f11c;
            FUN_0010cee0(0);
            FUN_00102810(g_9be688, (void *)a->b4);
            g_1d21e10 = g_1d21e10 + 1;
        }
    }
}
