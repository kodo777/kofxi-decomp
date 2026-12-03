#include "symbols.h"

extern void pad_getCreditsStub(int, unsigned char *);
extern char s_3661b0[];
extern char s_3661b8[];

#define DRAW(X, S) gfx_drawString(X, 464.0f, 17.0f, 512.0f, S, g_9bd538, 0, 1, -1, 0)
#define TRIPLE(X0, X1, X2, I2, I1) \
    r = g_3660c0[(I2) + 32]; \
    DRAW(X0, r); \
    DRAW(X1, s_3661b8); \
    r = g_3660c0[(I1) + 32]; \
    DRAW(X2, r)

/* hud_drawCredits 0x1756B0, 1984 bytes */
/* desc: Reads the two credit records and draws their labels, counts and fraction digits. */
void hud_drawCredits(unsigned char *p)
{
    unsigned char s[6];
    float x;
    char *r;
    int t, u, v, w;

    pad_getCreditsStub(0, &s[0]);
    pad_getCreditsStub(1, &s[3]);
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
    if (p[7] != 1) {
        if (s[0] != 0) {
            r = g_3660c0[(unsigned char)u + 32];
            DRAW(128.0f, r);
        }
    } else {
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
