#include "symbols.h"
#include "camera.h"

/* obj_scriptOpSetYBelowBottom 0x32B3E0, 176 bytes */
typedef struct { unsigned short a; unsigned short b; } S0;
typedef struct { char pad[2]; short b; char pad2[124]; float f; } S1;

static inline unsigned short scale_u16(unsigned short v, float f)
{
    return (unsigned short)((float)(unsigned int)v * f);
}

/* desc: Script opcode that places the object a scaled distance below either a fixed height of 672 or the camera view bottom. */
int obj_scriptOpSetYBelowBottom(S0 *p, S1 *q)
{
    unsigned short w = scale_u16(p->b, q->f);
    if (p->a != 0) {
        q->b = w + 672;
    } else {
        q->b = g_cam.viewBottom + w;
    }
    return 2;
}
