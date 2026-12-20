/* NON-MATCHING best attempt: seed from the 2026-12-21 library-label audit pilot (relabelled game): pilot shape 91.1%, aligned 52%, same length (123 words): sprite pointer register differs (t9 vs v1). */
#include "symbols.h"
typedef unsigned long long u64;
extern __int128 g_1befcc0, g_1bf31b0;
extern u64 g_1befcd0, g_1befcd8, g_1befce0, g_1befce8, g_1befcf0, g_1befcf8, g_1befd00, g_1befd08, g_1befd10, g_1befd18, g_1befd20, g_1befd28;
extern int g_1befd30[];

void FUN_001a7b70(void)
{
    int i, j;
    int *p;
    int x, y;
    g_1befcc0 = 0;
    *(int *)&g_1befcc0 = 0x1000034E;
    g_1befcd0 = 0x1000000000000004ULL;
    g_1befcd8 = 0xE;
    g_1befce0 = 0;
    g_1befce8 = 0x3F;
    g_1befcf0 = 0x200000066802A300ULL;
    g_1befcf8 = 6;
    g_1befd00 = 0x60;
    g_1befd08 = 0x14;
    g_1befd10 = 5;
    g_1befd18 = 8;
    g_1befd20 = 0x60AB40000000808CULL;
    g_1befd28 = 0x513513;
    p = g_1befd30;
    for (i = 0, y = 0; i < 14; i++, y += 32) {
        for (j = 0, x = 0; j < 10; j++) {
            p[0] = j * 1024; p[1] = i * 512; p[2] = 0; p[3] = 0;
            p[4] = 0x80; p[5] = 0x80; p[6] = 0x80; p[7] = 0x40;
            p[8] = j * 1024 + 0x6C00; p[9] = i * 512 + 0x7200; p[10] = 0; p[11] = 0;
            x += 64;
            p[12] = x * 16 - 8; p[13] = (y + 32) * 16 - 8; p[14] = 0; p[15] = 0;
            p[16] = 0x80; p[17] = 0x80; p[18] = 0x80; p[19] = 0x40;
            p[20] = x * 16 + 0x6C00; p[21] = (y + 32) * 16 + 0x7200; p[22] = 0; p[23] = 0;
            p += 24;
        }
    }
    g_1bf31b0 = 0;
    *(int *)&g_1bf31b0 = 0x70000000;
}
