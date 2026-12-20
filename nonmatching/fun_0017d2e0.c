/* NON-MATCHING best attempt: no new gain: unsigned const forms (0xfu/0x0fu/F/15/15u), bitfield attempt, d as uint/ushort/int/short, manual inline of repeat, no-d recompute, OR operand variants (a%16u, casts, wider masks, identity algebra) all keep 97.8% or worse. */
/* NON-MATCHING best attempt: best 97.8%: 'if (g_9bb6a8[i] > 63)' (not '>= 64') gives the target's slti at (97.7 -> 97.8). Left: the '|= a & 0xf' is CSE'd with the earlier dir test (ours andi t4,v1,0xffff) where target recomputes andi t2,a0,0xf, plus the b&0xf temp in t1 not v1. No gain: pragma opt_common_subs off 22.6%; '|= pad_dir(a)', u8 d = a&0xf for the test+final if, repeat block as separate inline with (i,a,d) params: all byte-identical 97.8%. Untried: '|= a & 0xfu' (unsigned constant, different CSE key), a 4-bit bitfield for the dir flag. */
/* NON-MATCHING best attempt: 97.7%. Body as static inline with unsigned char param cracked the
 * s0/s1/s2 allocation (82.5% -> 96.2%); 'if ((t & 0xf) != 0)' gave the double andi (97.7%).
 * Left: target recomputes 'a & 0xf' (andi t2,a0,0xf) for the |= and keeps (t&0xf) in v1 for the
 * final if; ours CSEs t. 'if (t & 0xf)' at the end too: 93.8%. slti uses at in target.
 * Retry 2026-11-27: t = pad_dir(a) (inline returning x & 0xf) also 97.7% with fewer diff lines
 * (only the |= CSE and slti at left). No gain: final '(t&0xf)!=0' 93.8%, u16 h = t&0xf as flag
 * 93.8%, 't = a&0xf; t &= 0xf' 86.2%, '|= (u8)a & 0xf' 91.8%. CW CSEs a&0xf every way tried. */
#include "symbols.h"

extern unsigned short pad_getSlotInput(int a, int b);
extern unsigned short g_9bb6b0[];
extern short g_9bb6b8[];
extern short g_9bb6c0[];
extern unsigned char g_9bb6a8[];
extern unsigned short g_repeatDelayTbl[];

static inline unsigned short pad_dir(unsigned short x)
{
    return x & 0xf;
}

static inline void pad_repeat(unsigned char i, unsigned short a, unsigned char d)
{
    if (--g_9bb6b8[i] <= 0) {
        g_9bb6b0[i] |= a & 0xf;
        g_9bb6b8[i] = g_repeatDelayTbl[(g_9bb6a8[i] & 0x30) >> 4];
        if (d)
            g_9bb6c0[i] = 1;
    }
}

static inline void pad_update(unsigned char i)
{
    unsigned short a = pad_getSlotInput(i, 1);
    unsigned short b = pad_getSlotInput(i, 2);
    unsigned short t;
    unsigned char d;
    g_9bb6b0[i] = 0;
    if (g_9bb6c0[i] > 0)
        g_9bb6c0[i]--;
    if (g_9bb6c0[i] <= 0) {
        t = b & 0xf;
        if (t != 0) {
            g_9bb6b0[i] = t;
            g_9bb6a8[i] = 0;
            g_9bb6b8[i] = g_repeatDelayTbl[(g_9bb6a8[i] & 0x30) >> 4];
        }
    }
    d = a & 0xf;
    if ((d & 0xf) != 0) {
        g_9bb6a8[i]++;
        if (g_9bb6a8[i] > 63)
            g_9bb6a8[i] = 63;
    } else {
        g_9bb6a8[i] = 0;
    }
    pad_repeat(i, a, d);
    g_9bb6b0[i] |= b & 0xf00;
    g_9bb6b0[i] |= a & 0x3000;
}

/* FUN_0017d2e0 0x17D2E0 */
void FUN_0017d2e0(void)
{
    unsigned char i;
    for (i = 0; i < g_9bdaa0; i++) {
        pad_update(i);
    }
}
