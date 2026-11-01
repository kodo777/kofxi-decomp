/* NON-MATCHING best attempt: best 68.0%: packet writer like 0x301130 plus g_9cb280!=0 flag; target hoists lui/reloads of g_1c0a458 into s0-s4 and schedules differently (ours 488 vs 496 bytes). Tried int/long long t, int-cast P/W macros, struct Pkt pointer global; none reproduce the hoisting */
#define g_1c0a458 g_1c0a458_int
#include "symbols.h"
#undef g_1c0a458

struct Pkt {
    long long q[12];
    int w[16];
};
extern struct Pkt *g_1c0a458;

/* FUN_0020be50 0x20be50, 496 bytes */
void FUN_0020be50(int a, int b, int c)
{
    long long t;
    g_1c0a458->q[0] = 0x1000000000000004LL;
    g_1c0a458->q[1] = 14;
    g_1c0a458->q[2] = 0;
    g_1c0a458->q[3] = 63;
    g_1c0a458->q[4] = 0x2007D00D55310000LL | (unsigned int)(c * 8 + 0x3480);
    g_1c0a458->q[5] = 6;
    t = g_9cb280 != 0;
    g_1c0a458->q[6] = (t << 5) | (t << 6);
    g_1c0a458->q[7] = 20;
    g_1c0a458->q[8] = 5;
    g_1c0a458->q[9] = 8;
    g_1c0a458->q[10] = 0x40AB400000008001LL;
    g_1c0a458->q[11] = 0x5353;
    g_1c0a458->w[0] = 0;
    g_1c0a458->w[1] = 0;
    g_1c0a458->w[2] = 0;
    g_1c0a458->w[3] = 0;
    g_1c0a458->w[4] = a * 16 + 0x6C00;
    g_1c0a458->w[5] = b * 16 + 0x7200;
    g_1c0a458->w[6] = 0xF0000000;
    g_1c0a458->w[7] = 0;
    g_1c0a458->w[8] = 512;
    g_1c0a458->w[9] = 512;
    g_1c0a458->w[10] = 0;
    g_1c0a458->w[11] = 0;
    g_1c0a458->w[12] = (a + 32) * 16 + 0x6C00;
    g_1c0a458->w[13] = (b + 32) * 16 + 0x7200;
    g_1c0a458->w[14] = 0xF0000000;
    g_1c0a458->w[15] = 0;
    g_1c0a458++;
}
