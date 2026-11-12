/* NON-MATCHING best attempt: best 92.1%: only final block (g_415d80/g_415d48/g_415d50 stores) differs in register allocation/scheduling (a0/a1/v1 swaps); id=param reuse, int n, (int)(long long)n sum, (unsigned int)old store matched rest. tried long long n, k temp, (long long)n add */
#include "symbols.h"

extern int g_415d08;
extern int g_415d00;
extern int g_415d48;
extern unsigned long long g_415d50[];
extern unsigned char g_415d80[];
extern unsigned short g_35e110[];
extern int g_392090[];
extern char s_3dce00[], s_3dce20[], s_3dce38[], s_3dce50[];
extern void FUN_001284a8(char *, ...);
extern void FUN_0014acb0(unsigned short, int);
extern int FUN_0014ad20(unsigned short, int);

/* FUN_0014b550 0x14B550, 480 bytes */
int FUN_0014b550(unsigned short a, int b, int c)
{
    unsigned short i;
    int n;

    a = a & 0x3f;
    if ((int)a >= 48) {
        FUN_001284a8(s_3dce00, a);
        a = 48;
    }
    for (i = 0; i < 6; i++) {
        if (g_415d80[i] == (unsigned short)a) {
            g_415d80[b & 0xff] = a;
            g_415d50[b & 0xff] = g_415d50[i];
            FUN_001284a8(s_3dce50, (unsigned short)a);
            return 1;
        }
    }
    if (g_415d08 == 0) {
        FUN_0014acb0(g_35e110[(unsigned short)a], g_415d48);
        FUN_001284a8(s_3dce20, c & 0xff, (unsigned short)a, g_392090[(unsigned short)a]);
        return 0;
    }
    if (FUN_0014ad20(g_35e110[(unsigned short)a], g_415d48) == 0)
        return 0;
    n = g_415d00 << 11;
    FUN_001284a8(s_3dce38);
    {
        int old = g_415d48;
        int k = b & 0xff;
        g_415d80[k] = a;
        g_415d48 = old + (int)(long long)n;
        g_415d50[k] = (unsigned int)old;
    }
    return 1;
}
