/* NON-MATCHING best attempt: best 76.4%: all diffs are scheduling of lbu g_9cb280 / precomputed c1*16+8,c2*16+8 (target computes them before p[6] store); tried six-variable const split, hoisting u/v, moving f load later (worse 62.9%) */
#include "symbols.h"

extern int g_39a850[];
extern int g_39a860[];

int FUN_0020a680(unsigned char arg0);

void FUN_0020a6f0(int x, int y, int w, int h, int c0, int id, int c1, int c2, int dx, int dy, int flag)
{
    long long *p;
    int *q;
    int idx;
    long long f;
    long long six;
    int t;
    int u;
    int v;

    idx = FUN_0020a680(id & 0xff);
    if (flag == 0) {
        p = (long long *)g_1c0a470;
    } else {
        p = (long long *)g_1c0a460;
    }
    q = (int *)p;
    p[0] = 0x1000000000000004LL;
    p[1] = 14;
    p[2] = 0;
    p[3] = 63;
    six = 6;
    p[4] = g_39a850[idx] | (0x61310000 | (six << 32)) | ((long long)g_39a860[idx] << 37) | ((long long)0x20000000 << 32);
    p[5] = six;
    f = g_9cb280 != 0;
    p[6] = (f << 5) | (f << 6);
    p[7] = 20;
    p[8] = 5;
    p[9] = 8;
    p[10] = 0x8001 | ((long long)0x60AB4000 << 32);
    p[11] = 0x413413;
    u = c1 * 16 + 8;
    v = c2 * 16 + 8;
    q[24] = u;
    q[25] = v;
    q[26] = 0;
    q[27] = 0;
    q[28] = 128;
    q[29] = 128;
    q[30] = 128;
    q[31] = c0;
    q[32] = x * 16 + 27648;
    if (g_9cb280 == 0) {
        t = y * 16 + 28928;
    } else {
        t = y * 16 + 28928 - 32768;
        t = ((t * 448) / 480) & ~15;
    }
    q[33] = t;
    q[34] = -22477;
    q[35] = 0;
    q[36] = (c1 + dx) * 16;
    q[37] = (c2 + dy) * 16;
    q[38] = 0;
    q[39] = 0;
    q[40] = 128;
    q[41] = 128;
    q[42] = 128;
    q[43] = c0;
    q[44] = (x + w) * 16 + 27648;
    if (g_9cb280 == 0) {
        t = (y + h) * 16 + 28928;
    } else {
        t = (y + h) * 16 + 28928 - 32768;
        t = ((t * 448) / 480) & ~15;
    }
    q[45] = t;
    q[46] = -22477;
    q[47] = 0;
    if (flag == 0) {
        g_1c0a470 = (__int128 *)(q + 48);
        g_1c0a070 += 1;
    } else {
        g_1c0a460 = (__int128 *)(q + 48);
        g_1c0a078 += 1;
    }
}
