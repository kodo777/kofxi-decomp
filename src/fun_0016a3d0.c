#include "symbols.h"

typedef struct RbEnt { unsigned short a; unsigned short b; } RbEnt;
typedef struct RbBuf {
    char pad[0x1a];
    unsigned short w1;
    RbEnt e1[64];
    unsigned short w2;
    RbEnt e2[64];
} RbBuf;

extern char s_362dd0[];

/* pad_appendInputScript 0x16A3D0, 640 bytes */
/* desc: Appends the entries of an input script to a slot's two input ring buffers, recursing once for a marked entry. */
int pad_appendInputScript(RbBuf *p, unsigned short *q, int flag)
{
    int n = *q++;
    unsigned short s0 = p->w1 + n;
    unsigned short s6 = p->w2 + n;
    int i = 0;
    if (n > 0) {
        do {
            unsigned short v = q[0];
            unsigned short m = q[2];
            unsigned short idx = (v & 0xfe0) >> 5;
            int t;
            q += 3;
            if (!(unsigned short)(v & 0x4000)) {
                unsigned short x;
                int k1 = (s0 - i + 64) % 64;
                int k2 = (s6 - i + 64) % 64;
                if (m & 1) x = 1;
                else if (m & 2) x = 2;
                else if (m & 4) x = 4;
                else if (m & 8) x = 8;
                else if (m & 0x10) x = 5;
                else if (m & 0x20) x = 9;
                else if (m & 0x40) x = 6;
                else if (m & 0x80) x = 10;
                else x = 0;
                if (x & 0xf0) x &= 0xff0f;
                p->e1[k1].b = x;
                t = idx + 1;
                p->e1[k1].a = t;
                p->w1 = (p->w1 + 1) % 64;
                p->e2[k2].b = x;
                p->e2[k2].a = t;
                p->w2 = (p->w2 + 1) % 64;
            } else {
                if (flag) return 0;
                pad_appendInputScript(p, (unsigned short *)s_362dd0, 1);
            }
            i++;
        } while (i < n);
    }
    return 1;
}
