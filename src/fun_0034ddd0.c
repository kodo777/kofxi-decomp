#include "symbols.h"

extern int g_9e95a0;
extern int g_9e95a4;
extern int g_9e95a8;
extern int g_9e95ac;
extern unsigned short g_3d9080;
extern int g_1ddfe50;
extern unsigned char g_1de4318[];
extern char s_405260[];
extern char s_405280[];
extern int FUN_00342eb0(void);
extern void FUN_0010f948(char *s, ...);
extern void *FUN_00127120(void *d, const void *s, int n);
void FUN_0034df90(void);

/* FUN_0034ddd0 0x34DDD0, 448 bytes */
void FUN_0034ddd0(void)
{
    int pkt[21];
    int n;

    if (g_1dedd90 == 4) {
        g_9e95a8 = 0;
    }
    n = 0;
    n += g_9e95a0;
    n += g_9e95a4;
    n += g_9e95a8;
    n += g_9e95ac;
    FUN_0010f948(s_405260, n);
    if (FUN_00342eb0() == 0) {
        n = 0;
    }
    if (g_1ddfe50 == 2) {
        n = 0;
    }
    FUN_001272d8(&pkt[0], 0, 0x54);
    pkt[0] = g_3d40b0;
    pkt[1] = g_1ddfe50;
    FUN_001272d8(&pkt[2], 0, 4);
    pkt[3] = n;
    pkt[4] = g_3d9080;
    FUN_001272d8(&pkt[5], 0, 0x40);
    g_1de4318[4] = g_1ddfe50;
    FUN_00127120(&pkt[5], g_1de4318, 10);
    FUN_0010f948(s_405280, g_1de4318[0], g_1de4318[1], g_1de4318[2], g_1de4318[3],
                 g_1de4318[4], g_1de4318[5], g_1de4318[6], g_1de4318[7], g_1de4318[8], g_1de4318[9]);
    g_9e9478 = 0x100000;
    FUN_0020fe58(g_1ddeab8, 0x1160, pkt, 0x54);
    FUN_00347260((void *)FUN_0034df90);
}
