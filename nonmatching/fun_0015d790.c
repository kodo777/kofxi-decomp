/* NON-MATCHING best attempt: best 93.9%: only scheduling/regalloc differs; target stores g_9b4070 byte (via t1 ptr) before g_9b4074=1 (li t0), ours hoists g_9b4074 store and reg-allocs a1/a2/a3 differently. Tried: struct V4 copies, int/ptr local for 4070, volatile q, signed g_9b4074 (fixed lb), if/else order (fixed branch) */
#include "symbols.h"

typedef struct V4 {
    float v[4];
} V4;

typedef struct TObj {
    char pad[0x10];
    V4 *f10;
} TObj;

extern TObj *task_create(void (*)(void), char *, int, int, int);
extern void FUN_0015d550(void);
extern char s_3dd320[];
extern signed char g_9b4070[];
extern signed char g_9b4074;
void FUN_0015ca40(V4 *d, float x, int w, float y, float z);

/* FUN_0015d790 0x15D790, 496 bytes */
void FUN_0015d790(char *o)
{
    TObj *t;
    V4 *p;
    signed char *q;
    V4 a, b, c, d;

    if (g_9b4074 == 0) {
        t = task_create(FUN_0015d550, s_3dd320, 0x39, 0x4c, 0);
        if (t != 0) {
            FUN_0015c870(0x33, FUN_00189f20(*(unsigned int *)(o + 0xdc)), 0, 0);
            q = &g_9b4070[(*(unsigned int *)(o + 0xdc) & 0xc) >> 2];
            *q = *q + 4;
            g_9b4074 = 1;
            p = t->f10;
            FUN_0015ca40(&a, -400.0f, 0xff000000, -564.0f, 3.0f);
            p[0] = a;
            FUN_0015ca40(&b, 400.0f, 0xff000000, -564.0f, 3.0f);
            p[1] = b;
            FUN_0015ca40(&c, -400.0f, 0xff0000ff, -264.0f, 3.0f);
            p[2] = c;
            FUN_0015ca40(&d, 400.0f, 0xff0000ff, -264.0f, 3.0f);
            p[3] = d;
            ((unsigned char *)p)[0x40] = 1;
            ((unsigned char *)p)[0x49] = 4;
            ((unsigned char *)p)[0x4a] = 0;
            if (((unsigned char *)o)[0x8c] & 2) {
                ((unsigned char *)p)[0x48] = 1;
            } else {
                ((unsigned char *)p)[0x48] = 0;
            }
        }
    }
}
