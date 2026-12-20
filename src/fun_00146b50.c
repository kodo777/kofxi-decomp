#include "symbols.h"
extern void FUN_003046e0(int col, int z, float *v, int n, float a, float b);

typedef struct { short *p; } Inner;
extern Inner *side_getOpponentPointTask(int);
extern void actor_requestScriptJump(char *obj, unsigned short a);

/* bullet_cmdJumpIfOpponentBoxOverlap 0x146B50, 1168 bytes */
/* desc: Script command that jumps depending on whether a box does or does not overlap the opponent's box, with a debug rectangle. */
int bullet_cmdJumpIfOpponentBoxOverlap(unsigned short *p, char *obj)
{
    char *t;
    short hit = 0;
    unsigned short a = p[0];
    short w1 = p[1] * *(float *)(obj + 0x90);
    short h1 = p[2] * *(float *)(obj + 0x90);
    short w2 = p[3] * *(float *)(obj + 0x90);
    short h2 = p[4] * *(float *)(obj + 0x90);
    short flag = *(short *)(p + 5);
    short qw;
    short qh;
    short x, y;
    short dx;
    short dy;
    t = *(char **)((char *)side_getOpponentPointTask(*(int *)(obj + 0xdc)) + 0x10);
    qw = *(unsigned char *)(t + 0x357) * *(float *)(t + 0x90);
    qh = *(unsigned char *)(t + 0x358) * *(float *)(t + 0x94);
    if (*(unsigned char *)(obj + 0x8c) & 2)
        x = *(short *)obj + w1;
    else
        x = *(short *)obj - w1;
    if (*(unsigned char *)(obj + 0x8c) & 1)
        y = *(short *)(obj + 2) + h1;
    else
        y = *(short *)(obj + 2) - h1;
    dx = math_fabsf(*(short *)t - x);
    dy = math_fabsf(*(short *)(t + 2) - y);
    if (dx <= qw + w2 && dy <= qh + h2)
        hit = 1;
    if (flag == 0 && hit == 1) {
        actor_requestScriptJump(obj, a);
    } else if (flag == 1 && hit == 0) {
        actor_requestScriptJump(obj, a);
    }
    if (g_9ba208 & 0x800) {
        float v[10];
        v[0] = x - w2;
        v[2] = x - w2;
        v[8] = x - w2;
        v[4] = x + w2;
        v[6] = x + w2;
        v[1] = y - h2;
        v[7] = y - h2;
        v[9] = y - h2;
        v[3] = y + h2;
        v[5] = y + h2;
        FUN_003046e0(0xffff00, 0, v, 5, 1.0f, *(float *)(obj + 4));
    }
    return 6;
}
