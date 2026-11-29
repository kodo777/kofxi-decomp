#include "symbols.h"
#include "camera.h"

extern int math_compareOp(int a, int b, int op);
extern int obj_scriptRequest(short *obj, unsigned short v);

/* obj_scriptOpJumpIfPos 0x32BA40, 240 bytes */
/* desc: Script opcode that switches script when both the X and Y position comparisons, absolute or camera-relative, are true. */
int obj_scriptOpJumpIfPos(unsigned short *a, short *b)
{
    unsigned short v = a[0];
    unsigned short op1 = a[2];
    short c1 = a[3];
    unsigned short op2 = a[4];
    short c2 = a[5];
    short x, y;
    int r1;
    int r2;
    if (a[1] != 0) {
        x = b[0];
        y = b[1];
    } else {
        x = g_cam.viewLeft - b[0];
        y = g_cam.viewTop - b[1];
    }
    r1 = math_compareOp(x, c1, op1) & 0xffff;
    r2 = math_compareOp(y, c2, op2) & 0xffff;
    if ((r1 != 0) && (r2 != 0)) {
        obj_scriptRequest(b, v);
    }
    return 6;
}
