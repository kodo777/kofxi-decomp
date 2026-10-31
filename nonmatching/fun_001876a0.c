/* NON-MATCHING best attempt: best 92.7%: logic and instruction count match, only register allocation differs (target v=a1, a=a2, t=t2, side=t0; ours uses v1/a2/a6/a4). Tried local decl orders, unsigned v/t, int d, else/if order */
#include "symbols.h"

/* FUN_001876a0 0x1876A0, 256 bytes */
void FUN_001876a0(char *p)
{
    unsigned v;
    unsigned t;
    char *side;
    short *m;
    short *a;

    if (g_1d4d918 & 0x10100) return;
    if (*(unsigned char *)(p + 0x4f0) & 0x80) return;
    v = *(unsigned *)(p + 0xdc);
    a = (short *)(p + 0x4a6);
    t = (v & 0x30) >> 4;
    side = (char *)g_sides + ((v & 0xc) >> 2) * 0x248;
    m = (short *)(side + t * 0x20 + 0x14c);
    if (*(unsigned char *)(side + 3) == t) return;
    if (*(int *)(p + 0x49c) & 0x10000) return;
    if (m[5] == m[4]) {
        *(short *)(side + 0x36) = 600;
    } else {
        int d = a[4];
        short n = a[2] - 1;
        a[2] = n;
        if (n < 0) {
            a[2] = a[3];
            m[4] = m[4] + d;
            if (m[5] < m[4]) m[4] = m[5];
        }
    }
}
