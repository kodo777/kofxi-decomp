#include "symbols.h"
#include "divcheck.h"
typedef struct V4 { float x, y, z, w; } V4;
typedef struct Obj {
    V4 f[4];
    signed char b40;
    char pad41[3];
    float f44;
    signed char b48;
    signed char b49;
    signed char b4a;
} Obj;
#include "camera.h"
extern signed char g_9b4074;
extern float g_360d50;
extern float g_360d54;
extern float g_360d58;
extern float g_360d5c;
extern float g_360d60;
extern float g_360d64;
extern float g_360d68;
extern signed char g_9b4070[];
extern void gfx_makeVertex(float *d, float x, int w, float y, float z);
extern unsigned char gfx_stepQuadSideColor();
extern void gfx_mirrorQuadVertically();
extern void gfx_setDrawOffsetStub();
extern void gfx_drawVertexStripStub();
extern void gfx_beginPolygonBatchStub();
void fx_createToolBackStripeTask(float arg, signed char side);
void fx_toolBackTask(int *arg);
void fx_createToolBackTask(Actor *o);

/* fx_createToolBackStripeTask 0x15D110, 1088 bytes */
/* desc: task_create of the stripe task named TOOL_BACK, builds its four vertices for either side */
void fx_createToolBackStripeTask(float arg, signed char side)
{
    Task *t;
    Obj *o;
    V4 a0, b0, c0, e0, a1, b1, c1, e1;
    float f;

    t = task_create(fx_toolBackStripeTask, "TOOL_BACK", 0x39, 0x4c, 0);
    if (t != 0) {
        o = t->work;
        o->f44 = arg;
        o->b49 = 800 / (o->b40 = 40);
        o->b4a = -1;
        o->b48 = side;
        switch (side) {
        case 0:
            gfx_makeVertex(&a0.x, -256 - o->b40 * o->b49 / 2, 255, arg - 544.0f, 2.9f);
            o->f[0] = a0;
            gfx_makeVertex(&b0.x, -(o->b40 * o->b49 / 2), 0x800000ff, arg - 544.0f, 2.9f);
            o->f[1] = b0;
            f = 8.0f + (arg - 544.0f);
            gfx_makeVertex(&c0.x, -384 - o->b40 * o->b49 / 2, 255, f, 2.9f);
            o->f[2] = c0;
            gfx_makeVertex(&e0.x, -128 - o->b40 * o->b49 / 2, 0x800000ff, f, 2.9f);
            o->f[3] = e0;
            break;
        case 1:
            gfx_makeVertex(&a1.x, o->b40 * o->b49 / 2 + 256, 255, arg - 544.0f, 2.9f);
            o->f[0] = a1;
            gfx_makeVertex(&b1.x, o->b40 * o->b49 / 2, 0x800000ff, arg - 544.0f, 2.9f);
            o->f[1] = b1;
            f = 8.0f + (arg - 544.0f);
            gfx_makeVertex(&c1.x, o->b40 * o->b49 / 2 + 384, 255, f, 2.9f);
            o->f[2] = c1;
            gfx_makeVertex(&e1.x, o->b40 * o->b49 / 2 + 128, 0x800000ff, f, 2.9f);
            o->f[3] = e1;
            break;
        }
    }
}
/* fx_toolBackTask 0x15D550, 576 bytes */
/* desc: TOOL_BACK task: pulses the gradient background and spawns stripes in stages */
void fx_toolBackTask(int *arg)
{
    float m0[16];
    float m1[16];
    volatile float k[7];
    Obj *o;
    int t;

    k[0] = g_360d50;
    k[1] = g_360d54;
    k[2] = g_360d58;
    k[3] = g_360d5c;
    k[4] = g_360d60;
    k[5] = g_360d64;
    k[6] = g_360d68;
    if (g_9b4074 != 0) {
        o = *(Obj **)((char *)arg + 0x10);
        gfx_stepQuadSideColor(o, o->b40, 1, 0x10);
        t = gfx_stepQuadSideColor(o, (signed char)-o->b40, 0, 0x10);
        if ((unsigned char)t) {
            o->b40 = -o->b40;
        }
        gfx_mirrorQuadVertically(m0, o, 0);
        gfx_mirrorQuadVertically(m1, o, 1);
        gfx_beginOverlayDrawStub();
        gfx_setDrawOffsetStub(0, (g_cam.viewRight + g_cam.viewLeft) / 2, 0, 0);
        gfx_beginPolygonBatchStub(0);
        gfx_drawVertexStripStub(m0, 4);
        gfx_drawVertexStripStub(m1, 4);
        gfx_endPolygonBatchStub();
        gfx_endOverlayDrawStub();
        if (o->b49-- < 0) {
            o->b49 = 4;
            switch (o->b4a) {
            case 0:
                o->b4a++;
                fx_createToolBackStripeTask(k[3], o->b48);
                break;
            case 1:
                o->b4a++;
                fx_createToolBackStripeTask(k[2], o->b48);
                fx_createToolBackStripeTask(k[4], o->b48);
                break;
            case 2:
                o->b4a++;
                fx_createToolBackStripeTask(k[1], o->b48);
                fx_createToolBackStripeTask(k[5], o->b48);
                break;
            case 3:
                o->b4a++;
                fx_createToolBackStripeTask(k[0], o->b48);
                fx_createToolBackStripeTask(k[6], o->b48);
                break;
            }
        }
    } else {
        g_9b4074 = 0;
        task_destroy(arg);
    }
}
/* fx_createToolBackTask 0x15D790, 496 bytes */
/* desc: creates the TOOL_BACK background task for an actor's side if not already active */
void fx_createToolBackTask(Actor *o)
{
    Task *t;
    V4 *p;
    signed char *q;
    V4 a, b, c, d;

    if (g_9b4074 == 0) {
        t = task_create(fx_toolBackTask, "TOOL_BACK", 0x39, 0x4c, 0);
        if (t != 0) {
            fx_runCommand(0x33, side_getMemberTask(o->id), 0, 0);
            g_9b4070[(o->id & 0xc) >> 2] += 4;
            g_9b4070[4] = 1; /* = g_9b4074; the array alias keeps the store after the indexed one */
            p = t->work;
            gfx_makeVertex(&a.x, -400.0f, 0xff000000, -564.0f, 3.0f);
            p[0] = a;
            gfx_makeVertex(&b.x, 400.0f, 0xff000000, -564.0f, 3.0f);
            p[1] = b;
            gfx_makeVertex(&c.x, -400.0f, 0xff0000ff, -264.0f, 3.0f);
            p[2] = c;
            gfx_makeVertex(&d.x, 400.0f, 0xff0000ff, -264.0f, 3.0f);
            p[3] = d;
            ((unsigned char *)p)[0x40] = 1;
            ((unsigned char *)p)[0x49] = 4;
            ((unsigned char *)p)[0x4a] = 0;
            if (((unsigned char *)((char *)o))[0x8c] & 2) {
                ((unsigned char *)p)[0x48] = 1;
            } else {
                ((unsigned char *)p)[0x48] = 0;
            }
        }
    }
}
