/* NON-MATCHING best attempt: best 89.8%: all draw calls/branches match using TRIPLE macro + 'char *r = g_3660c0[i+32]; call(r)' hoisting and one u8 s[6] stack array; remaining diff is the digit divide section (target emits mult before div, a1=10 not a0, t/u/s0 reg alloc). Untried: int-typed t/u, s[0] copied to a local int before /10 and %10 */
#include "symbols.h"

extern void FUN_0019f6e0(int, unsigned char *);
extern char s_3661b0[];
extern char s_3661b8[];

#define DRAW(X, S) FUN_001788c0(X, 464.0f, 17.0f, 512.0f, S, g_9bd538, 0, 1, -1, 0)
#define TRIPLE(X0, X1, X2, I2, I1) \
    r = g_3660c0[(I2) + 32]; \
    DRAW(X0, r); \
    DRAW(X1, s_3661b8); \
    r = g_3660c0[(I1) + 32]; \
    DRAW(X2, r)

/* FUN_001756b0 0x1756B0, 1984 bytes */
void FUN_001756b0(unsigned char *p)
{
    unsigned char s[6];
    float x;
    char *r;
    unsigned char t, u, v, w;

    FUN_0019f6e0(0, &s[0]);
    FUN_0019f6e0(1, &s[3]);
    DRAW(44.0f, s_3661b0);
    x = 492.0f;
    if (p[7] != 1)
        x = 444.0f;
    DRAW(x, s_3661b0);
    if (p[7] != 1) {
        if (s[2] != 0) {
            TRIPLE(152.0f, 164.0f, 176.0f, s[2], s[1]);
        } else if (s[0] == 0) {
            TRIPLE(152.0f, 164.0f, 176.0f, s[2], s[1]);
        }
        if (s[5] != 0) {
            TRIPLE(552.0f, 564.0f, 576.0f, s[5], s[4]);
        } else if (s[3] == 0) {
            TRIPLE(552.0f, 564.0f, 576.0f, s[5], s[4]);
        }
    }
    t = s[0] / 10;
    u = s[0] % 10;
    if (t != 0) {
        r = g_3660c0[t + 32];
        DRAW(116.0f, r);
    }
    if (p[7] == 1) {
        r = g_3660c0[u + 32];
        DRAW(128.0f, r);
    } else if (s[0] != 0) {
        r = g_3660c0[u + 32];
        DRAW(128.0f, r);
    }
    v = s[3] / 10;
    w = s[3] % 10;
    if (p[7] != 1) {
        if (v != 0) {
            r = g_3660c0[v + 32];
            DRAW(516.0f, r);
        }
        if (s[3] != 0) {
            r = g_3660c0[w + 32];
            DRAW(528.0f, r);
        }
    } else {
        if (v != 0) {
            r = g_3660c0[v + 32];
            DRAW(564.0f, r);
        }
        r = g_3660c0[w + 32];
        DRAW(576.0f, r);
    }
}
