/* NON-MATCHING best attempt: best 97.0% (saved attempt unchanged). NEW LEAD 95.8%: param int b, c = b & 0xFF in the p= compare, print passes c, snd_startAfsRead keeps (unsigned char)b*0x46000 -> b now in s4, a in s5, 6 saved regs, frame 0x70 like target (b no longer coalesced with p); left: s/c colours swapped (s s1 vs s2, c s2 vs s1) and mult goes via move a1,s2 copy instead of s1 directly. Same with mult via c: 96.5% (b back in s0). Tried, no gain: *p == s order (bne still s2,v1), function-scope decls (97.0), opt_common_subs off (81.9%), int b with c=b&0xFF + (uchar)b elsewhere (93.4%). Next: from the 95.8 shape, steer c to colour before s (statement/decl order of s vs c, c as unsigned char) */
#include "symbols.h"

extern void FUN_001284a8(char *fmt, ...);
extern void snd_startAfsRead();
extern int snd_pollAfsRead();
extern char s_3dce00[], s_3dce20[], s_3dce38[];
extern int g_415d08;
extern unsigned char g_415d20;
extern unsigned short g_35e180[];
extern int g_392090[];
extern char g_47b2c0[];

/* FUN_0014b8a0 0x14B8A0, 464 bytes */
void FUN_0014b8a0(unsigned short a, unsigned char b)
{
    a = (unsigned short)a & 0x3F;
    if (a >= 48) {
        FUN_001284a8(s_3dce00, a);
        a = 48;
    }
    switch (g_415d20) {
    case 0:
        return;
    case 1: {
        unsigned short s;
        unsigned short *q;
        int c;
        unsigned char *p;
        s = a;
        q = &g_35e180[s];
        if (*q == 0xFFFF || s == *(p = &g_415d40 + (c = (unsigned char)b))) {
            g_415d20 = 0;
            return;
        }
        FUN_001b04a0(g_415d08);
        g_415d08 = 0;
        snd_startAfsRead(*q, g_47b2c0 + (unsigned char)b * 0x46000);
        FUN_001284a8(s_3dce20, (unsigned char)b, s, g_392090[s]);
        *p = a;
        g_415d20++;
        break;
    }
    case 2:
        if (snd_pollAfsRead(g_35e180[(unsigned short)a], g_47b2c0 + (unsigned char)b * 0x46000) != 0) {
            FUN_001284a8(s_3dce38);
            g_415d20 = 0;
        }
        break;
    }
}
