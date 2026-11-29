#include "symbols.h"
#include "camera.h"

typedef struct MemEnt { char pad[0x12]; short s12; char pad2[0x78]; unsigned char b8c; } MemEnt;
extern MemEnt *side_getMemberField10(int side, int member);

/* cam_getScrollStepX 0x31FB80, 464 bytes */
/* desc: Returns the X scroll step toward a target, limited so members stay in view and clamped to 32. */
long cam_getScrollStepX(int arg0)
{
    long res = 0;
    int i, j;
    unsigned char flags = 0xFF;
    long hi = 640;
    long lo = -640;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            MemEnt *e = side_getMemberField10(i, j);
            if (e != 0 && !(e->b8c & 8)) {
                short a = e->s12;
                short t = a - (g_cam.viewLeft + 32);
                if (t < (short)hi) hi = t;
                t = a - (g_cam.viewRight - 32);
                if ((short)lo < t) lo = t;
            }
        }
    }
    {
        long l, h, d;
        h = (short)hi;
        if (h <= 0) flags &= 0xF5;
        l = (short)lo;
        if (l >= 0) flags &= 0xFA;
        d = (short)((arg0 - 320) - (*(short *)&g_cam.scrollX));
        if (d < 0 && (flags & 5)) {
            if (d < l) res = l; else res = d;
        } else if (d > 0 && (flags & 0xA)) {
            if (h < d) res = h; else res = d;
        }
    }
    if (res < -31) res = -32;
    else if (res >= 32) res = 32;
    return res;
}
