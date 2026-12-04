#include "symbols.h"

typedef struct V4 { float x, y, z, w; } V4;
extern char s_3dd320[];
extern signed char g_9b4070[];
extern signed char g_9b4074;
extern void gfx_makeVertex(float *d, float x, int w, float y, float z);

/* fx_createToolBackTask 0x15D790, 496 bytes */
/* desc: creates the TOOL_BACK background task for an actor's side if not already active */
void fx_createToolBackTask(Actor *o)
{
    Task *t;
    V4 *p;
    signed char *q;
    V4 a, b, c, d;

    if (g_9b4074 == 0) {
        t = task_create(fx_toolBackTask, s_3dd320, 0x39, 0x4c, 0);
        if (t != 0) {
            FUN_0015c870(0x33, side_getMemberTask(o->id), 0, 0);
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
