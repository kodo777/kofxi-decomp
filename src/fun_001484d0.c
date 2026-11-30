#include "symbols.h"
#include "camera.h"

extern int math_compareOp(int a, int b, int op);
extern void actor_requestScriptJump(void *a, int b);

/* bullet_cmdJumpIfScreenPos 0x1484D0, 300 bytes
 * matched: decl order f,c,d,a,b (all with inits); f last scheduled the p[0] load late (99.8%). */
/* desc: Script command that jumps when both the object's x and y offsets from the stage or camera margins pass their comparisons. */
int bullet_cmdJumpIfScreenPos(unsigned short *p, short *q)
{
    int f = p[0];
    unsigned short c = p[2];
    unsigned short d = p[4];
    short a = p[3] * 2;
    short b = p[5] * 2;
    short x, y;
    int e, g;
    if (p[1] != 0) {
        x = q[0] - g_stage.marginLeft;
        y = g_stage.marginBottom - q[1];
    } else {
        x = q[0] - g_cam.marginLeft;
        y = g_cam.marginBottom - q[1];
    }
    e = math_compareOp(x, a, c) & 0xffff;
    g = math_compareOp(y, b, d) & 0xffff;
    if (e != 0 && g != 0) {
        actor_requestScriptJump(q, f);
    }
    return 6;
}
