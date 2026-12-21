/* NON-MATCHING best attempt: best 81.2%: row holds TWO functions (0x15abf0 and callback func_0015ACE0 at 0x15ace0, referenced from data7 table, so the unit must define func_0015ACE0). Fn1 remaining diffs: target hoists 'addiu a2,a2,8' at entry and keeps actor in a3 with a1 live as 2nd arg of FUN_0015c870(0x33,a1,0x3c,0); target reloads lh 0(a2) (ours narrows to lb 8(a2) when storing g_9bdb4e from a short then char-dividing), target stores g_9bdb4e (sb) with lh value before dsll32/dsra32 sign-extend; srl;andi ff;andi 3 pair. Tried a2+=8 with q[-8], signed char c local, unsigned shift cast. Fn2 (offset-based a2+8 lh vs target lh 0(a2); if/else chain order differs: target tests v==2, v==1, v==0 order) not tuned. g_9bdb4e (0x9bdb4e) added to symbols. */
#include "symbols.h"

/* FUN_0015abf0 0x15ABF0, 464 bytes (two functions: 0x15ABF0 and 0x15ACE0) */
int FUN_0015abf0(int a0, int *a1, char *a2)
{
    Actor *a = (Actor *)a1[4];
    unsigned char t;
    short s;
    signed char c;
    unsigned char *q;
    a2 += 8;
    q = (unsigned char *)a2;
    t = (unsigned char)((unsigned)q[-8] >> 1);
    g_92ef50 = t & 3;
    if (a->flipFlags & 2) {
        g_92ef50 = (unsigned char)(4 - t) & 3;
    }
    s = *(short *)a2;
    g_9bdb4e = s;
    c = s;
    g_9bdb4e = (c / 2) & 3;
    g_sides[(a->id & 0xC) >> 2].member[(a->id & 0x30) >> 4].m18 = 5;
    FUN_0015c870(51, a1, 60, 0);
    return 0;
}

int func_0015ACE0(int a0, int *a1, char *a2)
{
    Actor *a = (Actor *)a1[4];
    short v = *(short *)(a2 + 8) / 2;
    if (v == 2) {
        if (a->flipFlags & 2) {
            g_9b4510 = 32 - a->posX;
        } else {
            g_9b4510 = 1504 - a->posX;
        }
    } else if (v == 1) {
        if (a->flipFlags & 2) {
            g_9b4510 = 1504 - a->posX;
        } else {
            g_9b4510 = 32 - a->posX;
        }
    } else if (v == 0) {
        g_9b4510 = 768 - a->posX;
    }
    g_9b4508 = 0;
    return 0;
}
