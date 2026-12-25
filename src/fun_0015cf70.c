#include "symbols.h"
#include "camera.h"

extern unsigned char gfx_stepQuadSideColor();
extern void gfx_setDrawOffsetStub();
extern void gfx_drawVertexStripStub();
extern void gfx_beginPolygonBatchStub();
extern char g_9b4074;

typedef struct Obj {
    float f[4][4];
    signed char b40;
    char pad41[3];
    float f44;
    signed char b48;
    signed char b49;
    signed char b4a;
} Obj;

/* fx_toolBackStripeTask 0x15CF70, 416 bytes */
/* desc: TOOL_BACK task that moves and draws one gradient quad until its life expires */
void fx_toolBackStripeTask(int *arg)
{
    Obj *o;
    int i;
    float *p;
    int t;
    float f;

    if (g_9b4074 != 0) {
        o = *(Obj **)((char *)arg + 0x10);
        p = &o->f[0][0];
        for (i = 0; i < 4; i++) {
            if (o->b48 != 0) {
                *p = *p - o->b40;
            } else {
                *p = *p + o->b40;
            }
            p += 4;
        }
        if (o->b48 != 0) {
            t = gfx_stepQuadSideColor(o, o->b4a, 3, 0x20000000);
        } else {
            t = gfx_stepQuadSideColor(o, o->b4a, 2, 0x20000000);
        }
        if ((unsigned char)t) {
            o->b4a = -o->b4a;
        }
        gfx_beginOverlayDrawStub();
        gfx_setDrawOffsetStub(0, (g_cam.viewRight + g_cam.viewLeft) / 2, 0, 0);
        gfx_beginPolygonBatchStub(1);
        gfx_drawVertexStripStub(o, 4);
        gfx_endPolygonBatchStub();
        gfx_endOverlayDrawStub();
        if (o->b49-- < 0) {
            task_destroy(arg);
        }
        if (o->b49 == 5) {
            fx_createToolBackStripeTask(o->f44, o->b48);
        }
    } else {
        g_9b4074 = 0;
        task_destroy(arg);
    }
}
