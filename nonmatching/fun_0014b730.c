/* NON-MATCHING best attempt: best 99.0%: int a; a=(unsigned short)a&0x3f (#define n a) gives target's andi 0xffff+andi 0x3f (96.4->98.8). Separate int c index local + (u8)fc (or fl=fc) -> 99.0%. Left: 'n = 48' is addiu (target daddiu, u16 param gave daddiu but single andi), and fl/(u8)fc gets s0 / index s1 (target s1/s0, param c reg reused for index). Tried: u16 local n (worse), short a (worse), decl order (no change) */
#include "symbols.h"

extern char s_3dce00[], s_3dce20[], s_3dce38[];
extern unsigned short g_35e180[];
extern unsigned int g_392090[];
extern char g_47b2c0[];
extern int g_415d08;
extern int FUN_001284a8(char *, ...);
extern int FUN_0014acb0(int, char *);
extern int FUN_0014ad20(int, char *);

/* FUN_0014b730 0x14B730, 368 bytes */
#define n a
int FUN_0014b730(int a, int b, int fc)
{
    unsigned char v;
    unsigned short id;
    unsigned char fl;
    int c;
    a = (unsigned short)a & 0x3f;
    if (n >= 48) {
        FUN_001284a8(s_3dce00, n);
        n = 48;
    }
    if ((unsigned char)fc != 0) return 1;
    c = (unsigned short)n;
    if (g_35e180[c] == 0xffff) return 1;
    v = (unsigned char)b >= 3;
    if (g_415d08 == 0) {
        FUN_0014acb0(g_35e180[c], g_47b2c0 + v * 0x46000);
        FUN_001284a8(s_3dce20, (unsigned char)fc, c, g_392090[c]);
        return 0;
    }
    id = g_35e180[c];
    c = v;
    if (FUN_0014ad20(id, g_47b2c0 + c * 0x46000) == 0) return 0;
    (&g_415d40)[c] = n;
    FUN_001284a8(s_3dce38);
    return 1;
}
