#include "symbols.h"

extern char g_1dedddc0[];
extern unsigned char *g_3d4090;
void FUN_00127120(void *dst, void *src, int n);
void FUN_0020d730(unsigned short *dst, unsigned char *src);
void FUN_0034d130(void);

/* FUN_0034cf90 0x34CF90, 416 bytes */
void FUN_0034cf90(void)
{
    int *g = (int *)g_1dedddc0;
    unsigned short i;
    char *s;
    int pk[3];

    if (g[1] != 0) {
        i = 0;
        while (i < g[1]) {
            g_3d4090[i * 0xc8] = 0xff;
            s = (char *)g + i * 0xd8 + 0xa0;
            FUN_00127120(g_3d4090 + i * 0xc8 + 1, s, 0x10);
            g_3d4090[i * 0xc8 + 0x10] = 0;
            FUN_00127120(g_3d4090 + i * 0xc8 + 0x22, s + 0x1a, 0x10);
            g_3d4090[i * 0xc8 + 0x31] = 0;
            FUN_0020d730((unsigned short *)(g_3d4090 + i * 0xc8 + 0x44), g_3d4090 + i * 0xc8 + 1);
            FUN_0020d730((unsigned short *)(g_3d4090 + i * 0xc8 + 0x86), g_3d4090 + i * 0xc8 + 0x22);
            i++;
        }
    }
    FUN_001272d8(pk, 0, 12);
    pk[1] = g_1de4370 * 0x14 + 0xb;
    pk[0] = 0;
    pk[2] = 10;
    FUN_0020fe58(g_1ddeab8, 0x1410, pk, 12);
    net_setAwaitReplyNext(FUN_0034d130);
}
