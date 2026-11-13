/* NON-MATCHING best attempt: best 99.6%: only 'daddiu s4,zero,0x30' vs our 'addiu' (a=48 assignment) differs; tried int/long/char/ulong param types for a, a reused as id */
#include "symbols.h"

extern unsigned char g_415d80[];
extern unsigned long long g_415d50[];
extern int g_415d48;
extern unsigned short g_35e180[];
extern unsigned short g_35e110[];
extern int g_392090[];
extern char g_47b2c0[];
extern char s_3dce00[], s_3dce20[], s_3dce38[], s_3dce50[], s_3dce80[];
extern unsigned long FUN_0014adf0(unsigned short a, int b);
extern void FUN_001284a8(char *fmt, ...);

/* FUN_0014b2f0 0x14B2F0, 544 bytes */
void FUN_0014b2f0(int a, int b, int c)
{
    unsigned char cc;
    unsigned short i;
    unsigned long r;

    a = (unsigned short)a & 0x3F;
    if (a >= 48) {
        FUN_001284a8(s_3dce00, a);
        a = 48;
    }
    cc = c;
    if (cc == 0) {
        unsigned short s = a;
        if (g_35e180[s] != 0xFFFF) {
            unsigned char k =((unsigned char)b >= 3);
            unsigned char *p = &g_415d40 + k;
            if (*p != s) {
                FUN_0014adf0(g_35e180[s], (int)(g_47b2c0 + k * 0x46000));
                FUN_001284a8(s_3dce20, cc, s, g_392090[s]);
                *p = a;
                FUN_001284a8(s_3dce38);
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (g_415d80[i] == (unsigned short)a) {
            g_415d80[(unsigned char)b] = a;
            g_415d50[(unsigned char)b] = g_415d50[i];
            FUN_001284a8(s_3dce50, (unsigned short)a, g_415d50);
            return;
        }
    }
    g_415d80[(unsigned char)b] = a;
    g_415d50[(unsigned char)b] = (unsigned)g_415d48;
    r = FUN_0014adf0(g_35e110[(unsigned short)a], g_415d48);
    FUN_001284a8(s_3dce80, (unsigned short)a, (unsigned char)b, r);
    g_415d48 += (int)r;
}
