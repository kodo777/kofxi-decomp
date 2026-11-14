/* NON-MATCHING best attempt: best 92.8%: tail differs; target masks r1 (andi s0) in jal delay slot then beqz s0 + andi v0/beqzl v0; ours remasks r1 or tests via beqzl. Tried ushort/int r1,r2, casts, nested if, x/y load order (x=b[0] first fixes loads). */
#include "symbols.h"
#include "camera.h"

extern int math_compareOp(int a, int b, int op);
extern int FUN_0032a850(short *obj, unsigned short v);

/* FUN_0032ba40 0x32BA40, 240 bytes */
int FUN_0032ba40(unsigned short *a, short *b)
{
    unsigned short v = a[0];
    unsigned short op1 = a[2];
    short c1 = a[3];
    unsigned short op2 = a[4];
    short c2 = a[5];
    short x, y;
    unsigned short r1;
    unsigned short r2;
    if (a[1] != 0) {
        x = b[0];
        y = b[1];
    } else {
        x = g_cam.viewLeft - b[0];
        y = g_cam.viewTop - b[1];
    }
    r1 = (unsigned short)math_compareOp(x, c1, op1);
    r2 = math_compareOp(y, c2, op2);
    if (r1 != 0) {
        if ((r2 & 0xffff) != 0) {
            FUN_0032a850(b, v);
        }
    }
    return 6;
}
