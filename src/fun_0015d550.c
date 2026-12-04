#include "symbols.h"
#include "camera.h"

extern unsigned char gfx_stepQuadSideColor();
extern void FUN_0015cde0();
extern void FUN_0019f2f0();
extern void FUN_0019f400();
extern void FUN_0019f430();
extern signed char g_9b4074;
extern float g_360d50, g_360d54, g_360d58, g_360d5c, g_360d60, g_360d64, g_360d68;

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
        FUN_0015cde0(m0, o, 0);
        FUN_0015cde0(m1, o, 1);
        FUN_0019f2d0();
        FUN_0019f2f0(0, (g_cam.viewRight + g_cam.viewLeft) / 2, 0, 0);
        FUN_0019f430(0);
        FUN_0019f400(m0, 4);
        FUN_0019f400(m1, 4);
        FUN_0019f420();
        FUN_0019f2e0();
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
        task_destroy();
    }
}
