#include "symbols.h"


extern char s_3dd458[];
extern volatile char g_9b4820;

/* gfx_createSlideBoxTask 0x16A950, 256 bytes */
/* desc: creates a task that draws a quad moving toward a target position */
void gfx_createSlideBoxTask(short a, short b, short c, short d, int e, int f, int g, short h, int i)
{
    int *p;
    g_9b4820 = 0;
    p = task_create(gfx_slideBoxTask, s_3dd458, 10, 32, i)->work;
    p[0] = a << 16;
    p[1] = b << 16;
    p[2] = c << 16;
    p[3] = d << 16;
    p[4] = e;
    p[5] = f;
    p[6] = g;
    p[7] = h;
}
