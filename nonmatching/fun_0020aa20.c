/* NON-MATCHING best attempt: best 99.9% (was 92.3%): 5 words left, all in the loop tail: the *px += cx / *py += cy value is in a2 in the target, a0 in ours (0x168-0x188); needs a0 and a1 busy there. Gains: pointer loop px++/py++ with #pragma opt_unroll_loops off (px, py declared before p) 92.3->96.2; cx/cy computed after the X/Y stores, chains X[2]=X[3]=..., i=0 before px=X, u/v computed before f, f = (g_9cb280 != 0) & 0xFFFF as in FUN_0020a6f0 -> 99.9. No effect on the tail (same 5 words): separate or reordered increments, compound temp t, local pointer copies, inline helper for the adds or the rounding; worse: Y before X, X[i]/Y[i] indexing, second result in a temp, long long widening, masks. Next: permuter. */
#include "symbols.h"
#include "perm.h"

extern int g_39a850[];
extern int g_39a860[];
extern float math_cosDeg(int a);

int FUN_0020a680(unsigned char arg0);

#pragma opt_unroll_loops off

/* FUN_0020aa20 0x20AA20, 1536 bytes */
void FUN_0020aa20(int x, int y, unsigned w, unsigned h, int c0, int id, int u1, int u2, int dx, int dy, int flag, int ang)
{
    int i;
    int cx;
    int cy;
    int c1 = u1;
    int c2 = u2;
    int *px;
    int *py;
    long long *p;
    int *q;
    int idx;
    long long f;
    long long six;
    int t;
    int u;
    int v;
    int X[4];
    int Y[4];
    float s;
    float c;

    idx = FUN_0020a680(id & 0xff);
    if (flag == 0) {
        p = (long long *)g_1c0a470;
    } else {
        p = (long long *)g_1c0a460;
    }
    s = math_sinDeg(ang);
    c = math_cosDeg(ang);
    X[2] = X[3] = x + w;
    X[0] = X[1] = x;
    Y[0] = Y[2] = y;
    Y[1] = Y[3] = y + h;
    cx = x + (w >> 1);
    cy = y + (h >> 1);
    i = 0;
    px = X;
    py = Y;
    for (; i < 4; i++, px++, py++) {
        int a;
        int b;
        /* PERM region: loop tail: *px += cx / *py += cy temp in a2 in the target, a0 here (a0/a1 busy there) */
        PERM_RANDOMIZE(
        *px -= cx;
        *py -= cy;
        b = *px;
        a = *py;
        *px = (unsigned)(0.5 + ((float)b * c - (float)a * s));
        *py = (unsigned)(0.5 + ((float)b * s + (float)a * c));
        *px += cx;
        *py += cy;
        )
    }
    q = (int *)p;
    p[0] = 0x1000000000000004LL;
    p[1] = 14;
    p[2] = 0;
    p[3] = 63;
    six = 6;
    p[4] = g_39a850[idx] | (0x61310000 | (six << 32)) | ((long long)g_39a860[idx] << 37) | ((long long)0x20000000 << 32);
    p[5] = six;
    u = c1 * 16 + 8;
    v = c2 * 16 + 8;
    f = (g_9cb280 != 0) & 0xFFFF;
    p[6] = (f << 5) | (f << 6);
    p[7] = 20;
    p[8] = 5;
    p[9] = 8;
    p[10] = (unsigned __int128)0xC0AA400000008001ULL;
    p[11] = 0x0413413413413413LL;
    q[24] = u;
    q[25] = v;
    q[26] = 0;
    q[27] = 0;
    q[28] = 128;
    q[29] = 128;
    q[30] = 128;
    q[31] = c0;
    q[32] = X[0] * 16 + 27648;
    if (g_9cb280 != 0) {
        t = Y[0] * 16 + 28928;
        t -= 32768;
        t = ((t * 448) / 480 + 32768) & ~15;
    } else {
        t = Y[0] * 16 + 28928;
    }
    q[33] = t;
    q[34] = -22477;
    q[35] = 0;
    q[36] = c1 * 16;
    q[37] = (c2 + dy) * 16;
    q[38] = 0;
    q[39] = 0;
    q[40] = 128;
    q[41] = 128;
    q[42] = 128;
    q[43] = c0;
    q[44] = X[1] * 16 + 27648;
    if (g_9cb280 != 0) {
        t = Y[1] * 16 + 28928;
        t -= 32768;
        t = ((t * 448) / 480 + 32768) & ~15;
    } else {
        t = Y[1] * 16 + 28928;
    }
    q[45] = t;
    q[46] = -22477;
    q[47] = 0;
    q[48] = (c1 + dx) * 16;
    q[49] = c2 * 16;
    q[50] = 0;
    q[51] = 0;
    q[52] = 128;
    q[53] = 128;
    q[54] = 128;
    q[55] = c0;
    q[56] = X[2] * 16 + 27648;
    if (g_9cb280 != 0) {
        t = Y[2] * 16 + 28928;
        t -= 32768;
        t = ((t * 448) / 480 + 32768) & ~15;
    } else {
        t = Y[2] * 16 + 28928;
    }
    q[57] = t;
    q[58] = -22477;
    q[59] = 0;
    q[60] = (c1 + dx) * 16;
    q[61] = (c2 + dy) * 16;
    q[62] = 0;
    q[63] = 0;
    q[64] = 128;
    q[65] = 128;
    q[66] = 128;
    q[67] = c0;
    q[68] = X[3] * 16 + 27648;
    if (g_9cb280 != 0) {
        t = Y[3] * 16 + 28928;
        t -= 32768;
        t = ((t * 448) / 480 + 32768) & ~15;
    } else {
        t = Y[3] * 16 + 28928;
    }
    q[69] = t;
    q[70] = -22477;
    q[71] = 0;
    if (flag == 0) {
        g_1c0a070 += 1;
        g_1c0a470 = (__int128 *)(q + 72);
    } else {
        g_1c0a078 += 1;
        g_1c0a460 = (__int128 *)(q + 72);
    }
}
