#include "symbols.h"

extern char g_1dedddc0[];
extern unsigned char *g_3d4090;
void FUN_0020d730(unsigned short *dst, unsigned char *src);
extern void *FUN_00127120(void *d, const void *s, int n);
extern void FUN_002099d0(void *);
extern void FUN_0034d2a0(void);

/* FUN_0034d130 0x34D130, 368 bytes */
void FUN_0034d130(void)
{
    int *g = (int *)g_1dedddc0;
    unsigned short i;
    char *s;

    if (g[1] != 0) {
        i = 0;
        while (i < g[1]) {
            g_3d4090[i * 0xc8 + 0x7d0] = 0xff;
            s = (char *)g + (i + 10) * 0xd8 + 0xa0;
            FUN_00127120((char *)g_3d4090 + (i + 10) * 0xc8 + 1, s, 0x10);
            g_3d4090[i * 0xc8 + 0x7e0] = 0;
            FUN_00127120((char *)g_3d4090 + (i + 10) * 0xc8 + 0x22, s + 0x1a, 0x10);
            g_3d4090[i * 0xc8 + 0x801] = 0;
            FUN_0020d730((unsigned short *)(g_3d4090 + (i + 10) * 0xc8 + 0x44), g_3d4090 + (i + 10) * 0xc8 + 1);
            FUN_0020d730((unsigned short *)(g_3d4090 + (i + 10) * 0xc8 + 0x86), g_3d4090 + (i + 10) * 0xc8 + 0x22);
            i++;
        }
    }
    FUN_002099d0(FUN_0034d130);
    FUN_0034d2a0();
}
