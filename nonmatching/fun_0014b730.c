/* NON-MATCHING best attempt: best 99.6%: param 'unsigned short a' + 'a = (a & 0xffff) & 0x3f' gives target's andi 0xffff+andi 0x3f AND daddiu s3,48 (99.0->99.5; a u16/u8 type makes the 48 a daddiu, an int makes it addiu). Separate int c index + u8 param fc (or fl=fc) -> 99.6%. Left: only regalloc, (u8)fc/fl gets s0 (coalesced with param) and index c gets s1; target has fl in s1 and index reusing fc's s0. Tried: reuse fc as index (fc->s1, fl->s0, 99.5), if((fl=fc)!=0) (98.9), u8 local n (bad, no a coalesce). Permuter candidate (register-only). */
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
    unsigned char v;
    unsigned short id;
    int c;
    a =(a & 0xffff) & 0x3f;
    if (a >= 48) {
        FUN_001284a8(s_3dce00, a);
        a = 48;
    }
    if (fc != 0) return 1;
    c = (unsigned short)a;
    id = g_35e180[c];
    if (id == 0xffff) return 1;
    v = (unsigned char)b >= 3;
    if (g_415d08 == 0) {
        snd_startAfsRead(id, g_47b2c0 + v * 0x46000);
        FUN_001284a8(s_3dce20, fc, c, g_392090[c]);
        return 0;
    }
    c = v;
    if (snd_pollAfsRead(id, g_47b2c0 + c * 0x46000) == 0) return 0;
    (&g_415d40)[c] = a;
    FUN_001284a8(s_3dce38);
    return 1;
}
