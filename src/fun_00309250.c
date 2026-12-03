#include "symbols.h"
extern void FUN_001016b0(void *p, short a, int b, int c, int d, int e, int f, int g);
extern void FUN_00101970(void *p, int a);

extern char g_1d32140[];
extern char g_1d320d0[];
extern char g_1d321a0[];
extern char g_1d32da0[];
extern void FUN_001017f0(void *p, int a);
extern void FUN_00101150(int a, int b);

/* stage_initTextureDescriptors 0x309250, 992 bytes */
/* desc: Builds the texture and palette upload descriptors for each of the 32 stage texture slots according to its type. */
void stage_initTextureDescriptors(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        unsigned char t = g_1d33ba0[i];
        if (t == 8) {
            FUN_001014c8(g_1d32140, 0x3480, 4, 19, 0, 0, 256, 256);
            FUN_0010cee0(0);
            FUN_001017f0(g_1d32140, g_1d33b20[i]);
            FUN_00101150(0, 0);
            FUN_001016b0(g_1d320d0, 0x3480, 4, 0, 0, 0, 256, 64);
            FUN_0010cee0(0);
            FUN_00101970(g_1d320d0, g_1d33b20[i]);
            FUN_00101150(0, 0);
            if (i < 7) {
                FUN_001014c8(g_1d32da0 + i * 0x60, (i * 0x10000) / 4 / 64 + 0x3480, 4, 0, 0, 0, 256, 64);
                FUN_001014c8(g_1d321a0 + i * 0x60, (i * 0x400) / 4 / 64 + 0x3E80, 1, 0, 0, 0, 16, 16);
            } else {
                FUN_001014c8(g_1d32da0 + i * 0x60, 0x3B80, 4, 0, 0, 0, 256, 64);
                FUN_001014c8(g_1d321a0 + i * 0x60, 0x3E9C, 1, 0, 0, 0, 16, 16);
            }
        } else if (t == 4) {
            FUN_001014c8(g_1d32140, 0x3480, 4, 20, 0, 0, 256, 256);
            FUN_0010cee0(0);
            FUN_001017f0(g_1d32140, g_1d33b20[i]);
            FUN_00101150(0, 0);
            FUN_001016b0(g_1d320d0, 0x3480, 4, 0, 0, 0, 256, 32);
            FUN_0010cee0(0);
            FUN_00101970(g_1d320d0, g_1d33b20[i]);
            FUN_00101150(0, 0);
            if (i < 7) {
                FUN_001014c8(g_1d32da0 + i * 0x60, (i * 0x10000) / 4 / 64 + 0x3480, 4, 0, 0, 0, 256, 32);
                FUN_001014c8(g_1d321a0 + i * 0x60, (i * 0x400) / 4 / 64 + 0x3E80, 1, 0, 0, 0, 8, 2);
            } else {
                FUN_001014c8(g_1d32da0 + i * 0x60, 0x3B80, 4, 0, 0, 0, 256, 32);
                FUN_001014c8(g_1d321a0 + i * 0x60, 0x3E9C, 1, 0, 0, 0, 8, 2);
            }
        }
    }
}
