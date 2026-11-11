/* NON-MATCHING best attempt: best 96.4%: regalloc. Retry 2 (96.1%, build/scratch/fun_0014b730_attempt3.c) fixed branch 2 + daddiu 48: param 'unsigned short a; a &= 0x3f' (coalesces a/n in s3), reuse param c for index (c=(u16)a; later c=v, with id=g_35e180[c] local), fl=u8 copy of c. Left: target masks andi 0xffff then 0x3f (ours single andi), and c/fl get s1/s0 instead of s0/s1. Try int a with u8 local copy, fl decl order, c as u8/u16 param */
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
int FUN_0014b730(unsigned short a, int b, int c)
{
    unsigned char fl;
    unsigned char v;
    unsigned short id;
    a &= 0x3f;
    if (n >= 48) {
        FUN_001284a8(s_3dce00, n);
        n = 48;
    }
    fl = c;
    if (fl != 0) return 1;
    c = (unsigned short)n;
    if (g_35e180[c] == 0xffff) return 1;
    v = (unsigned char)b >= 3;
    if (g_415d08 == 0) {
        FUN_0014acb0(g_35e180[c], g_47b2c0 + v * 0x46000);
        FUN_001284a8(s_3dce20, fl, c, g_392090[c]);
        return 0;
    }
    id = g_35e180[c];
    c = v;
    if (FUN_0014ad20(id, g_47b2c0 + c * 0x46000) == 0) return 0;
    (&g_415d40)[c] = n;
    FUN_001284a8(s_3dce38);
    return 1;
}
