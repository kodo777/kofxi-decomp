/* NON-MATCHING best attempt: best 96.4%: regalloc only (b/c/i/fl saved-reg order s2/s0/s1 swapped, daddiu s3 vs addiu); tried int/u8/u16/long param+local types, local decl order */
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
int FUN_0014b730(long a, int b, int c)
{
    int i;
    unsigned char v;
    unsigned char fl;
    a = (unsigned short)a;
    a &= 0x3f;
    if (a >= 48) {
        FUN_001284a8(s_3dce00, a);
        a = 48;
    }
    fl = c;
    if (fl != 0) return 1;
    i = (unsigned short)a;
    if (g_35e180[i] == 0xffff) return 1;
    v = (unsigned char)b >= 3;
    if (g_415d08 == 0) {
        FUN_0014acb0(g_35e180[i], g_47b2c0 + v * 0x46000);
        FUN_001284a8(s_3dce20, fl, i, g_392090[i]);
        return 0;
    }
    if (FUN_0014ad20(g_35e180[i], g_47b2c0 + v * 0x46000) == 0) return 0;
    (&g_415d40)[v] = a;
    FUN_001284a8(s_3dce38);
    return 1;
}
