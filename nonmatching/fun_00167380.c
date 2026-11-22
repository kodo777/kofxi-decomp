/* NON-MATCHING best attempt: best 98.6%: was 84.0%; fixed by real callee prototypes (FUN_00168280 u16 ret, FUN_00167670(u16,u8)), unsigned short mask2, if(done){recurse}else{first-time} order, done declared before sub (stack 0xd0/0xcc), a*0x22e instead of ((a<<5)-a)*18. Remaining register-only: w0 0x4000 test needs its own reg (target a1, computed before s7/s5; w0/w1/w2 in a2/a0/v1 vs ours v1/a1/a0) and the 'and v0,v1,v0' operand order on mask2 (ret&msk and msk&ret both give v0,v0,v1; splitting into a temp then &= msk is worse, 97.6%). Tried: inline if(!(w0&0x4000)), same result as an fl variable. Permuter candidate. */
#include "symbols.h"

typedef struct { char pad[0x1c]; unsigned short len; unsigned short code; } HistEnt;
typedef struct { unsigned short pad[13]; unsigned short pos; unsigned int e[64]; } HistBuf;
extern HistBuf D_9B48C0[];
extern unsigned short FUN_00168280(unsigned short a);
extern int FUN_00167670(unsigned short a, unsigned char b);
extern unsigned short FUN_00171f40(int a, int b);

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
    int i, cnt;
    unsigned short mask2;
    unsigned char done = 0;
    unsigned short *sub;
    t = (HistBuf *)((char *)D_9B48C0 + a * 0x22e);
    p++;
    for (i = 0; i < n; i++) {
        unsigned short w0 = p[0], w1 = p[1], w2 = p[2];
        s7 = w0 & 0x1f;
        s5 = (w0 & 0xfe0) >> 5;
        p += 3;
        if (!(w0 & 0x4000)) {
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
                mask2 = msk & FUN_00168280(e->code);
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
            if (done) {
                if (FUN_00167380(a, sub, used, 1) == 0) return 0;
            } else {
                sub = (unsigned short *)FUN_00167670(FUN_00168280(FUN_00171f40(a, 0) & 0xff), 0);
                cnt = FUN_00167380(a, sub, used, 1);
                if (cnt == 0) {
                    sub = (unsigned short *)FUN_00167670(FUN_00168280(FUN_00171f40(a, 0) & 0xff), 1);
                    cnt = FUN_00167380(a, sub, used, 1);
                    if (cnt == 0) return 0;
                }
                used += cnt;
                done = 1;
            }
        }
    }
    return used;
}
