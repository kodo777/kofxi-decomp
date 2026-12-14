/* NON-MATCHING best attempt: best 99.8%: colorsolve hint worked: 'int k; ... k = fc; if (k != 0) return 1;' with k declared first and k passed to the s_3dce20 printf fixes all registers (99.6->99.8). Left: only the order of the two arg moves before the s_3dce20 call (target move a2,s0 (c) ; lw a3 ; move a1,s1 (k), ours a1 first). Tried: fc as printf arg (regs regress 99.6), u8 k (99.6), (unsigned short)a as a2 arg (99.8 same), g_392090[(unsigned short)a] (worse). Scheduler-order only: permuter candidate. */
#include "symbols.h"

extern char s_3dce00[], s_3dce20[], s_3dce38[];
extern unsigned short g_35e180[];
extern unsigned int g_392090[];
extern char g_47b2c0[];
extern int g_415d08;
extern int FUN_001284a8(char *, ...);
extern int snd_startAfsRead(int, char *);
extern int snd_pollAfsRead(int, char *);

/* FUN_0014b730 0x14B730, 368 bytes */
int FUN_0014b730(unsigned short a, int b, unsigned char fc)
{
    int k;
    unsigned char v;
    unsigned short id;
    int c;
    a =(a & 0xffff) & 0x3f;
    if (a >= 48) {
        FUN_001284a8(s_3dce00, a);
        a = 48;
    }
    k = fc;
    if (k != 0) return 1;
    c = (unsigned short)a;
    id = g_35e180[c];
    if (id == 0xffff) return 1;
    v = (unsigned char)b >= 3;
    if (g_415d08 == 0) {
        snd_startAfsRead(id, g_47b2c0 + v * 0x46000);
        FUN_001284a8(s_3dce20, k, c, g_392090[c]);
        return 0;
    }
    c = v;
    if (snd_pollAfsRead(id, g_47b2c0 + c * 0x46000) == 0) return 0;
    (&g_415d40)[c] = a;
    FUN_001284a8(s_3dce38);
    return 1;
}
