/* NON-MATCHING best attempt: best 84.0%: register alloc now matches (s0 e=t+idx*4, s6 t); remaining: spill slot done 0xd0 vs 0xc0 (target has extra 16-byte local), w0/w1/w2 load regs a2/a0/v1 vs v1/a1/a0, 0x4000 test precomputed in a1, 'and' operand order and double andi 0xffff on mask2 */
#include "symbols.h"

typedef struct { char pad[0x1c]; unsigned short len; unsigned short code; } HistEnt;
typedef struct { unsigned short pad[13]; unsigned short pos; unsigned int e[64]; } HistBuf;
extern HistBuf D_9B48C0[];
extern unsigned short FUN_00168280(unsigned short a);
extern int FUN_00167670(int a, int b);
extern int FUN_00171f40(int a, int b);

/* FUN_00167380 0x167380, 752 bytes */
int FUN_00167380(int a, unsigned short *p, int off, int flag)
{
    int s7;
    HistBuf *t;
    int s5;
    int hit;
    int idx;
    int used = 0;
    int m;
    HistEnt *e;
    int n = *p;
    int i, mask2, cnt;
    unsigned short *sub;
    unsigned char done = 0;
    t = (HistBuf *)((char *)D_9B48C0 + ((a << 5) - a) * 18);
    p++;
    for (i = 0; i < n; i++) {
        unsigned short w0 = p[0], w1 = p[1], w2 = p[2];
        int fl = w0 & 0x4000;
        s7 = w0 & 0x1f;
        s5 = (w0 & 0xfe0) >> 5;
        p += 3;
        if (!fl) {
            int msk = w1;
            m = w2;
            hit = 0;
            while (1) {
                if (used != 0 && hit == 0) {
                    s7 -= ((HistEnt *)((char *)t + idx * 4))->len;
                    if (s7 < 0) return 0;
                }
                idx = (t->pos - (used + off) + 64) % 64;
                e = (HistEnt *)((char *)t + idx * 4);
                mask2 = (unsigned short)(msk & FUN_00168280(e->code));
                if (m == 0 && mask2 == m) {
                    hit = 1;
                    s5 -= e->len;
                } else if (mask2 & m) {
                    hit = 1;
                    s5 -= e->len;
                } else if (hit != 0) {
                    return 0;
                }
                used++;
                if (hit == 1 && s5 <= 0) break;
                if (used + off >= 64) return 0;
            }
        } else {
            if (flag) return 0;
            if (!done) {
                sub = (unsigned short *)FUN_00167670(FUN_00168280(FUN_00171f40(a, 0) & 0xff), 0);
                cnt = FUN_00167380(a, sub, used, 1);
                if (cnt == 0) {
                    sub = (unsigned short *)FUN_00167670(FUN_00168280(FUN_00171f40(a, 0) & 0xff), 1);
                    cnt = FUN_00167380(a, sub, used, 1);
                    if (cnt == 0) return 0;
                }
                used += cnt;
                done = 1;
            } else {
                if (FUN_00167380(a, sub, used, 1) == 0) return 0;
            }
        }
    }
    return used;
}
