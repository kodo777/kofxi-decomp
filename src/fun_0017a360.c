#include "symbols.h"
typedef struct { float x, y, z; int c; } V;

/* gfx_drawFullScreenQuad 0x17A360, 112 bytes */
/* desc: Draws a full-screen 640x480 quad at depth 16 in one colour; used by the white and black fades. */
#pragma push
#pragma opt_propagation off
/* desc: Queues a single-colour quad covering the 640x480 screen at depth 16. */
void gfx_drawFullScreenQuad(int c)
{
    V v[4];

    v[0].c = c; v[1].c = c; v[2].c = c; v[3].c = c;
    v[0].x = 0.0f; v[0].y = 0.0f; v[0].z = 16.0f;
    v[1].x = 0.0f; v[1].y = 480.0f; v[1].z = 16.0f;
    v[2].x = 640.0f; v[2].y = 0.0f; v[2].z = 16.0f;
    v[3].x = 640.0f; v[3].y = 480.0f; v[3].z = 16.0f;
    gfx_queuePolygon(v, 4);
}
#pragma pop
