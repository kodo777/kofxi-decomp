/* NON-MATCHING best attempt: best 98.6%: parked phase 2 (Opus), no gain. Same register-only diff: w0&0x4000 computed last into reused w0 reg (target: own reg a1, first) and 'and v0,v1,v0' operand order on mask2. Tried this round, all 98.6% with identical diff: fl=w0&0x4000 temp before s7/s5; fl/w0/w1/w2/msk declared at function scope. Worse: if(fl){recurse}else{loop} flips block order (~big drop); reading p[0..2] directly without u16 locals 94.5% (loses andi 0xffff zext of w1/w2, so u16 locals are right). Register allocation only: permuter. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define pad_getDirectionSubMotion FUN_00167670_shared_h
#define pad_getLastSlotDirection FUN_00171f40_shared_h
#define g_padSlots g_padSlots_symbols_h
#include "symbols.h"
#undef g_padSlots
#undef pad_getDirectionSubMotion
#undef pad_getLastSlotDirection

typedef struct { char pad[0x1c]; unsigned short len; unsigned short code; } HistEnt;
typedef struct { unsigned short pad[13]; unsigned short pos; unsigned int e[64]; } HistBuf;
extern HistBuf g_padSlots[];
extern unsigned short pad_toDirBitInput(unsigned short a);
extern int pad_getDirectionSubMotion(unsigned short a, unsigned char b);
extern unsigned short pad_getLastSlotDirection(int a, int b);

/* FUN_00167380 0x167380, 752 bytes */
int FUN_00167380(int a, unsigned short *p, int off, int flag)
{
    unsigned short w0, w1, w2;
    int fl;
    int msk;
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
    t = (HistBuf *)((char *)g_padSlots + a * 0x22e);
    p++;
    for (i = 0; i < n; i++) {
        w0 = p[0]; w1 = p[1]; w2 = p[2];
        fl = w0 & 0x4000;
        s7 = w0 & 0x1f;
        s5 = (w0 & 0xfe0) >> 5;
        p += 3;
        if (!fl) {
            msk = w1;
            m = w2;
            hit = 0;
            while (1) {
                if (used != 0 && hit == 0) {
                    s7 -= ((HistEnt *)((char *)t + idx * 4))->len;
                    if (s7 < 0) return 0;
                }
                idx = (t->pos - (used + off) + 64) % 64;
                e = (HistEnt *)((char *)t + idx * 4);
                mask2 = msk & pad_toDirBitInput(e->code);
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
                sub = (unsigned short *)pad_getDirectionSubMotion(pad_toDirBitInput(pad_getLastSlotDirection(a, 0) & 0xff), 0);
                cnt = FUN_00167380(a, sub, used, 1);
                if (cnt == 0) {
                    sub = (unsigned short *)pad_getDirectionSubMotion(pad_toDirBitInput(pad_getLastSlotDirection(a, 0) & 0xff), 1);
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
