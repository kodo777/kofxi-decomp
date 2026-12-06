/* NON-MATCHING best attempt: best 99.9%: with pragma opt_dead_assignments off before the function (98.4 to 99.8) and fl = w0 & 0x4000 assigned between the w0 and w1 reads (99.8 to 99.9; fixes fl in a1, w1 a0, w2 v1). Only diff left: word 79 'and v0,v1,v0' (target) vs 'and v0,v0,v1' in mask2 = msk & pad_toDirBitInput(e->code). Tried: swapped C operands (no change); mask2 = call then mask2 &= msk (fixes operand order but adds andi zext, 98.8); mask2 = msk then mask2 &= call (frame +0x10, worse); no fl variable (worse). Next: int temp for the call result, msk as unsigned short or unsigned int, or permuter (register only). */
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
#pragma opt_dead_assignments off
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
        w0 = p[0]; fl = w0 & 0x4000; w1 = p[1]; w2 = p[2];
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
