/* NON-MATCHING best attempt: best 98.6%: int t/u/v/w assigned '(unsigned char)(s[0] / 10)' and indexed 'g_3660c0[(unsigned char)t + 32]' via r fixed the whole divide section (89.8 -> 98.6; passing g_3660c0[..] straight to the call without r was worse, 79.3). Only diff left: the 128.0f block branch order (target tests p[7]==1 with beql to the second copy and falls through to the s[0] test). Next try: 'if (p[7] != 1) { if (s[0] != 0) DRAW(128) } else DRAW(128)' */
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
    int t, u, v, w;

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
    t = (unsigned char)(s[0] / 10);
    u = (unsigned char)(s[0] % 10);
    if (t != 0) {
        r = g_3660c0[(unsigned char)t + 32];
        DRAW(116.0f, r);
    }
    if (p[7] == 1) {
        r = g_3660c0[(unsigned char)u + 32];
        DRAW(128.0f, r);
    } else if (s[0] != 0) {
        r = g_3660c0[(unsigned char)u + 32];
        DRAW(128.0f, r);
    }
    v = (unsigned char)(s[3] / 10);
    w = (unsigned char)(s[3] % 10);
    if (p[7] != 1) {
        if (v != 0) {
            r = g_3660c0[(unsigned char)v + 32];
            DRAW(516.0f, r);
        }
        if (s[3] != 0) {
            r = g_3660c0[(unsigned char)w + 32];
            DRAW(528.0f, r);
        }
    } else {
        if (v != 0) {
            r = g_3660c0[(unsigned char)v + 32];
            DRAW(564.0f, r);
        }
        r = g_3660c0[(unsigned char)w + 32];
        DRAW(576.0f, r);
    }
}
