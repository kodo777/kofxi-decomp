/* NON-MATCHING best attempt: best 91.8%: only cvt.s.w/swc1 scheduling differs (target converts A,C, stores o0,o1,o2,o7, then converts D,B; ours hoists all four cvts). Switch(mode) 0/1/2 with (short) casts on px/py as int matched the integer part; float temps and store reorder did not change scheduling. */
#include "symbols.h"
#include "camera.h"

/* FUN_00324000 0x324000, 560 bytes */
void FUN_00324000(float *o, short x, short y, short w, short h, short dx, short dy, unsigned short flags, float z, unsigned short mode, int idx)
{
    int px = (short)(x - w / 2);
    int py = (short)(y - h / 2);
    short b, a, d, c;
    float fa, fb, fc, fd;
    switch (mode) {
    case 0:
        break;
    case 1:
        px = (short)(px + g_cam.viewLeft);
        py = (short)(py + g_cam.viewTop);
        break;
    case 2:
        px = (short)(FUN_00151af0(idx, 0) + px);
        py = (short)(FUN_00151af0(idx, 1) + py);
        break;
    }
    if (flags & 1) {
        b = px;
        a = b + dx;
    } else {
        a = px;
        b = a + dx;
    }
    if (flags & 2) {
        d = py;
        c = d + dy;
    } else {
        c = py;
        d = c + dy;
    }
    o[0] = a;
    o[1] = c;
    o[2] = z;
    o[7] = a;
    o[8] = d;
    o[9] = z;
    o[14] = b;
    o[15] = c;
    o[16] = z;
    o[21] = b;
    o[22] = d;
    o[23] = z;
}
