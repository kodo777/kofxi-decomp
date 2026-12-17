#include "symbols.h"

extern unsigned char g_9e94f0;   /* 0x9E94F0 */
extern unsigned char g_1dfbea8;  /* 0x1DFBEA8 */
extern unsigned char g_1dfbea9;  /* 0x1DFBEA9 */
extern unsigned char g_1dfbeaa;  /* 0x1DFBEAA */
extern char s_9e9550[];          /* 0x9E9550 */

typedef struct Pkt {
    int a;
    int b;
    int c;
    char pad0c[0x44];
    char s[0x8c];
    int v;
    char padE0[0x37c - 0xe0];
} Pkt;

/* FUN_003437a0 0x3437A0, 224 bytes */
#pragma push
#pragma opt_addtogetherconstantpartsoftreeexpressions off
#pragma optimization_level 4
void FUN_003437a0(void)
{
    Pkt pk;
    unsigned char v;
    int k;
    int t;

    if (g_1dedd90 == 0) {
        v = g_9e94f0;
    } else {
        v = g_9e94f8;
    }
    FUN_001272d8(&pk, 0, 0x37c);
    k = 0;
    k += g_1dfbeaa;
    k <<= 8;
    k += v;
    t = k;
    k <<= 8;
    k += g_1dfbea9;
    k <<= 8;
    k += g_1dfbea8;
    pk.b = 0;
    pk.a = 1;
    g_1de4308 = g_1dfbea8;
    pk.c = 0;
    pk.v = k;
    FUN_00129f70(pk.s, s_9e9550, g_1dfbea9, t);
    FUN_0020fe58(g_1ddeab8, 0x1110, &pk, 0x37c);
}
#pragma optimization_level reset
#pragma pop
